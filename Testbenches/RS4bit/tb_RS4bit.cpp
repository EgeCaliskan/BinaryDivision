#include <memory>
#include <verilated.h>
#include <VRS4bit.h>
#include <verilated_vcd_c.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIM_TIME 200

vluint64_t sim_time = 0; //Simulator time
vluint64_t expected_value;
//---References---
//https://github.com/verilator/verilator/blob/master/examples/make_tracing_c/sim_main.cpp
//https://www.itsembedded.com/dhd/verilator_1/


void load_value(VRS4bit* dut, vluint64_t value, vluint64_t start_time){
    // DURATION: 2 x Tclk
    if(sim_time < start_time)
        return;
    int n_negedge = (sim_time % 2 == 1) + (sim_time - start_time) / 2;
    
    if(n_negedge == 1){
        dut -> loadval = value;
        dut -> load = 1;
    }
    if(n_negedge == 2){
        dut -> load = 0;
    }
}

void update_model(VRS4bit* dut){

    if(dut -> load){
        expected_value = dut -> loadval;
    }
    else{
        if(dut -> rshift)
            expected_value = expected_value >> 1;
    }
}
void right_shift(VRS4bit* dut, vluint64_t start_time, vluint64_t end_time){
    if(sim_time >= start_time && sim_time <= end_time){
        dut -> rshift = 1;
    }
}
int main(int argc, char** argv){

    const std::unique_ptr<VerilatedContext> contextp{new VerilatedContext}; // Verilator Context Pointer
    //---Verilator Context Config---
    contextp -> threads(atoi(argv[1]));
    contextp -> traceEverOn(true);
    contextp -> commandArgs(argc, argv);

    //---Model Instance---
    const std::unique_ptr<VRS4bit> RS4bit{new VRS4bit{contextp.get(), "TOP"}}; // Verilator Model Pointer

    //---Simulation & Trace---
    const std::unique_ptr<VerilatedVcdC> m_trace {new VerilatedVcdC}; //Trace object
    RS4bit -> trace(m_trace.get(), 1);
    m_trace -> open("waveform.vcd");

    //---Initialization---
    RS4bit -> loadval = 0;
    RS4bit -> rshift = 0;
    RS4bit -> load = 0;
    RS4bit -> clk = 0;
    expected_value = 0;
    //---MAIN LOOP---
    while(sim_time < MAX_SIM_TIME){
        RS4bit -> clk ^= 1;
        RS4bit -> eval();
        bool posedge = RS4bit -> clk == 1;
        if(posedge && (RS4bit -> outputval != expected_value )){
            printf("UNEXPECTED VALUE AT %d\n", (int)sim_time);
        }
        //---Input Reset---
        if(!posedge){
            RS4bit -> rshift = 0;
            RS4bit -> load = 0;
            RS4bit -> loadval = 0;

            load_value(RS4bit.get(), 15, 10);
            right_shift(RS4bit.get(), 15, 20);

            load_value(RS4bit.get(), 10, 30);
            load_value(RS4bit.get(), 15, 35); // Interrupting RShift!
            right_shift(RS4bit.get(), 30, 40);

            load_value(RS4bit.get(), 8, 50);
            right_shift(RS4bit.get(), 50, 55);
            right_shift(RS4bit.get(), 60, 65);
            update_model(RS4bit.get());
        }
            m_trace -> dump(sim_time);
            sim_time++;
    }

    m_trace -> close();
    RS4bit -> final();
}
