`default_nettype none

module top
    (
        input wire clk,
        input wire rst_n,
        input wire ena,

        output wire vga_hsync,
        output wire vga_vsync,
        output wire [1:0] vga_red,
        output wire [1:0] vga_green,
        output wire [1:0] vga_blue,

        output wire spi_sck,
        output wire [3:0] spi_sio_out,
        output wire [3:0] spi_sio_oe,
        input wire [3:0] spi_sio_in,
        output wire spi_flash_ss_n,
        output wire spi_psram_ss_n,

        input wire [7:0] input_pmod,
        output wire audio_out
    );

    soc #(.DEBUG(1)) soc(
        .clk(clk),
        .rst(!rst_n),

        .vga_red(vga_red),
        .vga_green(vga_green),
        .vga_blue(vga_blue),
        .vga_hsync(vga_hsync),
        .vga_vsync(vga_vsync),

        .spi_sck(spi_sck),
        .spi_sio_in(spi_sio_in),
        .spi_sio_out(spi_sio_out),
        .spi_sio_oe(spi_sio_oe),
        .spi_flash_ss_n(spi_flash_ss_n),
        .spi_psram_ss_n(spi_psram_ss_n),

        .input_pmod(input_pmod),
        .audio_out(audio_out)
    );
endmodule
/* verilator lint_on UNUSEDSIGNAL */
