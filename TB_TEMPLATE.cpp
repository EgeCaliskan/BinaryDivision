#define MODULE /* DEFINE MODULE HERE */
#define MAX_SIM_TIME /* DEFINE MAX SIM TIME HERE */

#define IMPORT_EXP(x) <V##x.h>
#define IMPORT(x) IMPORT_EXP(x)
#define V_EXP(x) V##x
#define V(x) V_EXP(x)
#include IMPORT(MODULE)


#include <memory>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include <stdlib.h>
#include <stdio.h>

vluint64_t sim_time = 0; //Simulator time
//---References---
//https://github.com/verilator/verilator/blob/master/examples/make_tracing_c/sim_main.cpp
//https://www.itsembedded.com/dhd/verilator_1/

bool inTime(vluint64_t start_time, vluint64_t end_time){
    return (sim_time >= start_time) && (sim_time < end_time);
}

int main(int argc, char** argv){

    const std::unique_ptr<VerilatedContext> contextp{new VerilatedContext}; // Verilator Context Pointer
    //---Verilator Context Config---
    contextp -> threads(atoi(argv[1]));
    contextp -> traceEverOn(true);
    contextp -> commandArgs(argc, argv);

    //---Model Instance---
    const std::unique_ptr<V(MODULE)> MODULE{new V(MODULE){contextp.get(), "TOP"}}; // Verilator Model Pointer

    //---Simulation & Trace---
    const std::unique_ptr<VerilatedVcdC> m_trace {new VerilatedVcdC}; //Trace object
    MODULE -> trace(m_trace.get(), 99);
    m_trace -> open("waveform.vcd");
    MODULE -> clk = 1;

       //---MAIN LOOP---
    while(sim_time < MAX_SIM_TIME){
        MODULE -> clk ^= 1;
        MODULE -> eval();

        //---DRIVE INPUTS & TEST---

        //---TICK SIMULATION---
        m_trace -> dump(sim_time);
        sim_time++;
    }

    m_trace -> close();
    MODULE -> final();
}
