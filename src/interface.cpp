#include "interface.h"

#include <poll.h>
#include <unistd.h>
#include <X11/Xatom.h>
#include <X11/Xlib.h>

#include <algorithm>
#include <array>
#include <cerrno>
#include <print>
#include <system_error>

namespace imp_verilog_sim
{

Interface::Interface()
    : m_pixels(1024 * 768)
{
    int fds[2];
    if (pipe(fds) == -1)
    {
        throw std::system_error(errno, std::system_category());
    }
    m_readFd = fds[0];
    m_writeFd = fds[1];

    m_thread = std::thread([this]()
        {
            interfaceThread();
        });

}

Interface::~Interface()
{
    if (m_thread.joinable())
    {
        std::unique_lock lock(m_mutex);
        m_stopping = true;
        lock.unlock();

        notify();
    }

    if (m_writeFd != -1)
    {
        ::close(m_writeFd);
    }
    if (m_readFd != -1)
    {
        ::close(m_readFd);
    }
}

void Interface::setPixels(std::span<const std::uint8_t> pixels)
{
    std::unique_lock lock(m_mutex);
    std::copy_n(pixels.begin(), std::min(pixels.size(), m_pixels.size()), m_pixels.begin());
    m_repaint = true;
    lock.unlock();

    notify();
}

void Interface::notify()
{
    if (m_writeFd == -1)
    {
        return;
    }

    char notify = 1;
    ::write(m_writeFd, &notify, sizeof(notify));
}

void Interface::interfaceThread()
{
    auto display = XOpenDisplay(nullptr);
    auto screen = DefaultScreen(display);
    auto blackPixel = BlackPixel(display, screen);
    auto whitePixel = WhitePixel(display, screen);
    auto window = XCreateSimpleWindow(
        display,
        RootWindow(display, screen),
        0,
        0,
        1024,
        768,
        0,
        blackPixel,
        whitePixel);
    XSelectInput(display, window, StructureNotifyMask | ExposureMask);
    XMapWindow(display, window);

    auto gc = XCreateGC(display, window, 0, nullptr);

    XSetForeground(display, gc, blackPixel);

    for (;;)
    {
        XEvent event;
        XNextEvent(display, &event);
        if (event.type == MapNotify)
        {
            break;
        }
    }

    std::string_view title = "Imp SoC Verilator Simulator";
    XChangeProperty(display, window, XA_WM_NAME, XA_STRING, 8, PropModeReplace, reinterpret_cast<const unsigned char*>(title.data()), title.size());

    std::vector<std::uint32_t> bitmap;
    bitmap.resize(1024 * 768);

    auto image = XCreateImage(
        display,
        DefaultVisual(display, screen),
        DefaultDepth(display, screen),
        ZPixmap,
        0,
        reinterpret_cast<char*>(bitmap.data()),
        1024,
        768,
        32,
        0
    );

    auto fd = ConnectionNumber(display);

    bool terminate = false;
    while (!terminate)
    {
        std::array<pollfd, 2> fds = {};
        fds[0].fd = fd;
        fds[0].events = POLLIN;
        fds[1].fd = m_readFd;
        fds[1].events = POLLIN;

        auto cnt = poll(fds.data(), fds.size(), -1);
        if (cnt == -1)
        {
            throw std::system_error(errno, std::system_category());
        }

        for (int i = 0; i != cnt; ++i)
        {
            if (fds[i].fd == fd && (fds[i].revents & POLLIN) == POLLIN)
            {
                while (XPending(display) > 0)
                {
                    XEvent event;
                    XNextEvent(display, &event);

                    if (event.type == Expose && event.xexpose.count == 0)
                    {
                        XPutImage(display, window, gc, image, 0, 0, 0, 0, 1024, 768);
                        XFlush(display);
                    }
                }
            }
            else if (fds[i].fd == m_readFd && (fds[i].revents & POLLIN) == POLLIN)
            {
                std::unique_lock lock(m_mutex);

                if (m_stopping)
                {
                    terminate = true;
                    break;
                }
                else if (m_repaint)
                {
                    std::println("Paint event");

                    auto src = m_pixels.begin();
                    auto dst = bitmap.begin();

                    while (src != m_pixels.end() && dst != bitmap.end())
                    {
                        std::uint8_t color222 = *src++;
                        std::uint32_t color8888 = 
                            (static_cast<std::uint32_t>(color222 & 0x30) << (2 + 16)) |
                            (static_cast<std::uint32_t>(color222 & 0x0C) << (4 + 8)) |
                            (static_cast<std::uint32_t>(color222 & 0x03) << 6);
                        *dst++ = color8888;
                    }
                    m_repaint = false;

                    lock.unlock();

                    XPutImage(display, window, gc, image, 0, 0, 0, 0, 1024, 768);
                    XFlush(display);
                }
            }
        }
    }
}

} // namespace imp_verilog_sim
