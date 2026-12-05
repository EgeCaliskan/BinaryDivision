module RS8bit (
    input clk,
    input [7:0] loadval,
    input load,
    input rshift,
    output [7:0] outputval
);

    logic [7:0] stored_val;
    logic [7:0] stored_val_next;
    always_ff @(posedge clk, posedge load) begin
        if (load) stored_val <= loadval;
        else stored_val <= stored_val_next;
    end

    always_comb begin
        if (rshift) stored_val_next = stored_val >> 1;
        else stored_val_next = stored_val;
    end

    assign outputval = stored_val;
endmodule
