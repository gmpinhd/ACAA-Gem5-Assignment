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

# Part 1  
## Step 1  
This step involves the installation of an Ubuntu Virtual Machine that 
contains the simulators that we mentioned earlier. We are give the option 
to install the VM through importing a pre-existing VM image or manually. 
For the scope of this project, we decided to proceed with the image 
import.  
## Step 2  
This step introduces us to the Gem5 Simulator and lets us experiment with 
its basic functionalities.  
### **Q1:** Attributes found in **starter_se.py**  
CPU Type:  
```python
cpu_types = {
    "atomic": (AtomicSimpleCPU, None, None, None),
    "minor": (MinorCPU, devices.L1I, devices.L1D, devices.L2),
    "hpi": (HPI.HPI, HPI.HPI_ICache, HPI.HPI_DCache, HPI.HPI_L2),
    "o3": (
        O3_ARM_v7a.O3_ARM_v7a_3,
        O3_ARM_v7a.O3_ARM_v7a_ICache,
        O3_ARM_v7a.O3_ARM_v7a_DCache,
        O3_ARM_v7a.O3_ARM_v7aL2,
    ),
}
```
CPU Clock Frequency = **4 GHz**  
CPU Cores = **1**  
CPU Voltage (V~DD~) = **1.2V**  
Memory Type & Capacity = **2 x 2GiB DDR3 @ 1600 MHz**  
Cache Levels = **L1** (Instruction & Data), **L2**  
### **Q2:**  
### **Q3:**  
#### **a.** We now execute our C program (sumRecursively.c) using two different 
CPU types - MinorCPU and TimingSimpleCPU
The simulation results can be found in the **/Results/sum_minor/stats.txt** 
and **/Results/sum_timing_simple/stats.txt** files respectively.