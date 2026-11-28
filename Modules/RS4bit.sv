module RS4bit (
    input clk,
    input [3:0] loadval,
    input load,
    input rshift,
    output [3:0] outputval
);

    logic [3:0] stored_val;
    logic [3:0] stored_val_next;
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
