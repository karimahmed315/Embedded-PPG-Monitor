// Top-level CPLD integration stub
module top (
    input  wire clk_in,
    input  wire rst_n,
    input  wire serial_in,
    input  wire data_ready,
    input  wire common_anode,
    output wire [6:0] seg,
    output wire       clk_div_out
);
    wire clk_slow;
    clock_divider #(.DIV(24)) u_div (.clk_in(clk_in), .rst_n(rst_n), .clk_out(clk_slow));

    wire shift_en, latch_display;
    control_fsm u_fsm (.clk(clk_slow), .rst_n(rst_n), .data_ready(data_ready), .shift_en(shift_en), .latch_display(latch_display));

    wire [15:0] shift_data;
    shift_register #(.WIDTH(16)) u_shift (.clk(clk_slow), .rst_n(rst_n), .shift_en(shift_en), .serial_in(serial_in), .parallel_out(shift_data));

    // Example: lower 4 bits to BCD decoder
    led_decoder u_dec (.bcd(shift_data[3:0]), .common_anode(common_anode), .seg(seg));

    assign clk_div_out = clk_slow;
endmodule
