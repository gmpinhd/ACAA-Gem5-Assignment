# Advanced Computer & Accelerator Architecture  
## Gem5 CPU Simulator Assignment

In this project, we are tasked to test various CPU achitectures with 
different design configurations in the Gem5 and QEMU emulators alike. 
This should help us validate our theoretical knowledge of modern CPU 
architecture by giving us a hands-on experience with real benchmarks 
running on real CPU architectures.

# Prerequisites  
Before we begin with the project itself, we first have to calculate 
a set of parameters, whose value will depend on the Student ID of each 
individual student taking the project. Let's proceed with the calculation:

| Parameter	| Value Calculation Formula		| Value		|
|:-------------:|---------------------------------------|:-------------:|
|**N**		| 10000 + 37 * (StudentID % 1000) 	|**22321**	|
|**B**		| StudentID % 5 			|**3** (qsort)	|
|**F**		| 1.5 + 0.25 * (StudentID % 9) 		|**1.5**	|
|**StudentID**  | N/A 					|**9333**	|

Now that we have calculated all parameters, we can proceed with the actual 
implementation of the project.

# Main Project: Part A  
## Part A - Step 1  
This step involves the installation of an Ubuntu Virtual Machine that 
contains the simulators that we mentioned earlier. We are give the option 
to install the VM through importing a pre-existing VM image or manually. 
For the scope of this project, we decided to proceed with the image 
import.  
## Part A - Step 2  
This step introduces us to the Gem5 Simulator and lets us experiment with 
its basic functionalities. To begin, we run the example **Hello World** 
simulation using the CPU archetype **minor** and analyze the results.
### [1] Attributes found in <starter_se.py> file.  
| Attribute		| Value / Description 				|
|-----------------------|:---------------------------------------------:|
| CPU Type		|**SimpleMinorCPU**				|
| CPU Clock Frequency	|**4 GHz**					|
| CPU Cores		|**1**						|
| CPU Voltage (V_DD)	|**1.2 V**					|
| Memory Type & Capacity|**2 GiB DDR3 @ 800 MHz**			|
| Cache Levels		|**L1** (Instruction), **L1** (Data), **L2**	|
### [2] Verifying the attributes' validity through the <config.ini> and <config.json> files and extracting more simulation info.  
#### a. Attribute Validity
**CPU Type**  
Found in \<config.ini\> (lines 68-74)
```[system.cpu_cluster.cpus]
type=BaseMinorCPU
clk_domain=system.cpu_cluster.clk_domain
cpu_id=0
```  
Found in \<config.json\> (lines 101-106)
```"cpus": [
    {
        "type": "BaseMinorCPU",
        "cxx_class": "gem5::MinorCPU",
        "name": "cpus",
        "path": "system.cpu_cluster.cpus"
```
### [3]  
#### a. We now execute our C program <sumRecursively.c> using two different CPU archetypes: MinorCPU and TimingSimpleCPU.  
The simulation results can be found in the  
`/Results/sum_minor/stats.txt` and  
`/Results/sum_timing_simple/stats.txt` files respectively.