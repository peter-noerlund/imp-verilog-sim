`default_nettype none

module spi_device
    #(
        parameter int SIZE=4096,
        parameter int ENABLE_WRITE=1
    )
    (
        input wire sck,
        input wire ss_n,
        input wire [3:0] sio_in,
        output wire [3:0] sio_out
    );

    bit [7:0] mem [0 : SIZE - 1]; /* verilator public_flat_rw */

    integer counter;

endmodule

