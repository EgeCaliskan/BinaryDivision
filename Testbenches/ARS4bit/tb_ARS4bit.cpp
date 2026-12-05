#define MODULE ARS4bit
#define MAX_SIM_TIME 200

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

vluint64_t expected_output = 0;
vluint64_t expected_GEQ = 0;
//---References---
//https://github.com/verilator/verilator/blob/master/examples/make_tracing_c/sim_main.cpp
//https://www.itsembedded.com/dhd/verilator_1/


bool inTime(vluint64_t start_time, vluint64_t end_time){
    return (sim_time >= start_time && sim_time < end_time);
}

void loadValue(VARS4bit* dut, int value, vluint64_t start_time){
    if(sim_time == start_time){
        dut  -> loadVal = value;
        dut -> load = 1;
    }
}

void subtract(VARS4bit* dut, vluint64_t time){
    if(sim_time == time){
        dut -> subtract = 1;
    }
}
void setCompVal(VARS4bit* dut, int value, vluint64_t start_time, vluint64_t end_time){
    if(inTime(start_time, end_time)){
        dut -> compVal = value;
    }
}

void rShift(VARS4bit* dut, vluint64_t start_time, vluint64_t end_time){
    if(inTime(start_time, end_time)){
        dut -> rShift = 1;
    }
}
vluint64_t max(int a, int b){
    return a > b? (vluint64_t) a : (vluint64_t) b;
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
    int n_errors = 0;
       //---MAIN LOOP---
    while(sim_time < MAX_SIM_TIME){
        MODULE -> clk ^= 1;
        MODULE -> eval();

        bool posedge = (sim_time % 2);
        if(!posedge){ // RESET INPUTS ON NEGEDGE
            MODULE -> rShift = 0;
            MODULE -> compVal = 0;
            MODULE -> subtract = 0;
            MODULE -> load = 0;
            MODULE -> loadVal = 0;
        }

        //---DRIVE INPUTS & TEST---
        if(!posedge){
            loadValue(MODULE.get(), 12, 10);
            setCompVal(MODULE.get(), 8, 10, 20);
            subtract(MODULE.get(), 14);
            setCompVal(MODULE.get(), 13, 22, 40);
            rShift(MODULE.get(), 30, 35);
            loadValue(MODULE.get(), 10, 32);
            subtract(MODULE.get(), 30);
            setCompVal(MODULE.get(), 3, 36, 40);
            subtract(MODULE.get(), 38);

        }

        //---UPDATE GOLDEN MODEL---
        if(posedge){
            expected_GEQ = MODULE -> outputVal >= MODULE -> compVal;
            if(MODULE -> load) expected_output = MODULE -> loadVal;
            else if(MODULE -> rShift) expected_output = expected_output >> 1;
            else if(MODULE -> subtract) expected_output = max(0, (int)expected_output - (int)MODULE -> compVal);
        }

        //---CHECK GOLDEN MODEL ON POSEDGE---
        if(posedge){
            if(expected_GEQ != MODULE -> checkGEQ || expected_output != MODULE -> outputVal){
                printf("EXPECTED VALUE NOT FOUND (%d - %d)\n",(int) expected_output,  (int)sim_time);
                n_errors++;
            }
        }

        //---TICK SIMULATION---
        m_trace -> dump(sim_time);
        sim_time++;
    }
    
    m_trace -> close();
    MODULE -> final();
    if(n_errors == 0){
        printf("\n ***NO ERRORS FOUND!***\n\n");
    }
    else
        printf("\n ***%d ERRORS FOUND!***\n\n", n_errors);
}
