// Control state machine stub: orchestrates serial capture -> shift -> display update
module control_fsm (
    input  wire clk,
    input  wire rst_n,
    input  wire data_ready,
    output reg  shift_en,
    output reg  latch_display
);
    typedef enum logic [1:0] {IDLE=2'b00, SHIFT=2'b01, LATCH=2'b10} state_t;
    state_t state, next;
    reg [3:0] shift_count;

    always @(posedge clk or negedge rst_n) begin
        if(!rst_n) begin
            state <= IDLE; shift_count <= 0; shift_en <= 0; latch_display <= 0;
        end else begin
            state <= next;
            case(state)
                SHIFT: if(shift_en) shift_count <= shift_count + 1'b1; else shift_count <= shift_count;
                default: shift_count <= 0;
            endcase
        end
    end

    always @* begin
        next = state; shift_en = 0; latch_display = 0;
        case(state)
            IDLE: if(data_ready) next = SHIFT;
            SHIFT: begin
                shift_en = 1;
                if(shift_count == 4'd15) next = LATCH; // example width 16 bits
            end
            LATCH: begin
                latch_display = 1;
                next = IDLE;
            end
        endcase
    end
endmodule
