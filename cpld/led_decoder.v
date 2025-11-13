// BCD (0-9) to 7-segment (common anode or cathode selectable) decoder
module led_decoder (
    input  wire [3:0] bcd,
    input  wire       common_anode,
    output reg  [6:0] seg // a b c d e f g
);
    always @* begin
        case(bcd)
            4'd0: seg = 7'b1111110;
            4'd1: seg = 7'b0110000;
            4'd2: seg = 7'b1101101;
            4'd3: seg = 7'b1111001;
            4'd4: seg = 7'b0110011;
            4'd5: seg = 7'b1011011;
            4'd6: seg = 7'b1011111;
            4'd7: seg = 7'b1110000;
            4'd8: seg = 7'b1111111;
            4'd9: seg = 7'b1111011;
            default: seg = 7'b0000001; // dash or blank
        endcase
        if(common_anode) seg = ~seg;
    end
endmodule
