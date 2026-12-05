module ARS4bit (
    input clk,
    input [7:0] compVal,
    input [3:0] loadVal,
    input load,
    input subtract,
    input rShift,
    output [3:0] outputVal,
    output checkGEQ
);

    logic [3:0] stored_val;
    logic [3:0] stored_val_next;
    logic GEQ;

    always_ff @(posedge clk) begin
        stored_val <= stored_val_next;
        if (load) stored_val <= loadVal;
    end

    always_comb begin
        GEQ = ({4'b0, stored_val} >= compVal);
        stored_val_next = stored_val;
        if (rShift) stored_val_next = stored_val >> 1;
        else if (subtract) begin
            if (GEQ) {4'b0000, stored_val_next} = {4'b0000, stored_val} - compVal;
            else stored_val_next = 0;
        end
    end

    assign outputVal = stored_val;
    assign checkGEQ  = GEQ;
endmodule

