
#Taken inspiration from https://www.itsembedded.com/dhd/verilator_2/
#My heartfelt thanks to It's Embedded!

MODULE = RS4bit
N_PARALLEL = 16

Testbench: Modules/$(MODULE).sv Testbenches/$(MODULE)/tb_$(MODULE).cpp
	mkdir -p Testbenches/$(MODULE)/obj_dir
	verilator -Wall --trace --Mdir Testbenches/$(MODULE)/obj_dir -cc Modules/$(MODULE).sv --exe ../tb_$(MODULE).cpp 

Simulate: Testbench
	make -C Testbenches/$(MODULE)/obj_dir -f V$(MODULE).mk V$(MODULE) -j $(N_PARALLEL)
	cd ./Testbenches/RS4bit/; ./obj_dir/V$(MODULE) $(N_PARALLEL)

Waves: Simulate
	~/Downloads/surfer/surfer Testbenches/$(MODULE)/waveform.vcd

Clean:
	rm -r Testbenches/$(MODULE)/obj_dir/

