# Advanced Computer & Accelerator Architecture  
## Gem5 CPU Simulator Assignment  
### Georgios A. Mpinos | Student ID: 9333

In this project, we are tasked to test various CPU achitectures with 
different design configurations in the Gem5 and QEMU emulators alike. 
This should help us validate our theoretical knowledge of modern CPU 
architecture by giving us a hands-on experience with real benchmarks 
running on real CPU architectures.

# Prerequisites  
Before we begin with the project itself, we first have to calculate 
a set of parameters, whose value will depend on the Student ID of each 
individual student taking the project. Let's proceed with the calculations:

| Parameter	| Value Calculation Formula		| Value		|
|:-------------:|---------------------------------------|:-------------:|
|**N**		| 10000 + 37 * (StudentID % 1000) 	|**22321**	|
|**B**		| StudentID % 5 			|**3** (qsort)	|
|**F**		| 1.5 + 0.25 * (StudentID % 9) 		|**1.5**	|
|**StudentID**  | N/A 					|**9333**	|

Now that we have calculated all parameters, we can proceed with the actual 
implementation of the project.

# Main Project | Part 1  
## Part 1 - Step 1  
This step involves the installation of an Ubuntu Virtual Machine that 
contains the simulators that we mentioned earlier. We are give the option 
to install the VM through importing a pre-existing VM image or manually. 
For the scope of this project, we decided to proceed with the image 
import.  
## Part 1 - Step 2  
This step introduces us to the Gem5 Simulator and lets us experiment with 
its basic functionalities. To begin, we run the example **Hello World** 
simulation using the CPU archetype **minor** and analyze the results.
### [Q1] Attributes found in <starter_se.py> file.  
| Attribute		| Value / Description 					|
|-----------------------|:-----------------------------------------------------:|
| CPU Type		|**SimpleMinorCPU**					|
| CPU Clock Frequency	|**4 GHz**						|
| CPU Core Count	|**1**							|
| CPU Voltage (V_DD)	|**1.2 V**						|
| Memory Capacity	|**2 GiB**						|
| Memory Clock Frequency|**800 MHz** (Dual Channel)				|
| Cache Levels		|**L1** (Instruction), **L1** (Data), **L2**		|
| Cache Size		|**48 KiB** (L1I), **32 KiB** (L1D), **1 MiB** (L2)	|
| Cache Associativity	|**3-Way** (L1I), **2-Way** (L1D), **16-Way** (L2)	|
### [Q2] Verifying the attributes' validity through the <config.ini> and <config.json> files and extracting more simulation info.  
### [Q2.a] Attribute Validity
- **CPU Type**  

Found in **\<config.ini\>** (lines 68-74)
```
[system.cpu_cluster.cpus]
type=BaseMinorCPU
clk_domain=system.cpu_cluster.clk_domain
cpu_id=0
```  
Found in **\<config.json\>** (lines 101-106)
```
"cpus": [
    {
        "type": "BaseMinorCPU",
        "cxx_class": "gem5::MinorCPU",
        "name": "cpus",
        "path": "system.cpu_cluster.cpus"
```
- **CPU Clock Frequency**  

Found in **\<config.ini\>** (lines 60-66)
```
[system.cpu_cluster.clk_domain]
type=SrcClockDomain
clock=250
domain_id=-1
eventq_index=0
init_perf_level=0
voltage_domain=system.cpu_cluster.voltage_domain
```
Found in **\<config.json\>** (lines 76-88)
```
"clk_domain": {
    "type": "SrcClockDomain",
    "cxx_class": "gem5::SrcClockDomain",
    "name": "clk_domain",
    "path": "system.cpu_cluster.clk_domain",
    "clock": [
        250
    ],
    "domain_id": -1,
    "eventq_index": 0,
    "init_perf_level": 0,
    "voltage_domain": "system.cpu_cluster.voltage_domain"
}
```
Since we know that Gem5 by default uses a simulation frequency of 10^12 
ticks per second, meaning that each tick represents **1 ps** and we can 
see that our CPU has a clock period of 250 ticks (or **250 ps**), we can 
calculate the CPU's clock frequency as f = 1/T = 1/250\*10^-12 = 4\*10^9 Hz 
= **4 GHz.**  
- **CPU Core Count**  

Found in **\<config.ini\>** (line 117)
```
numThreads=1
```
Found in **\<config.json\>** (line 1839)
```
"numThreads": 1
```
- **CPU Voltage**  
Found in **\<config.ini\>** (lines 1690-1693)
```
[system.cpu_cluster.voltage_domain]
type=VoltageDomain
eventq_index=0
voltage=1.2
```
Found in **\<config.json\>** (lines 91-100)
```
"voltage_domain": {
    "type": "VoltageDomain",
    "cxx_class": "gem5::VoltageDomain",
    "name": "voltage_domain",
    "path": "system.cpu_cluster.voltage_domain",
    "eventq_index": 0,
    "voltage": [
        1.2
    ]
}
```
- **Memory Capacity**  

Found in **\<config.ini\>** (lines 23-24)
```
mem_ranges=0:2147483648
```
Found in **\<config.json\>** (lines 91-100)
```
"mem_ranges": [
    "0:2147483648"
]
```
The memory range value indicates the number of available physical 
addresses inside the memory, with each address corresponding to 1 Byte 
(B) of data. Therefore, since 2,147,483,648 = 2^31, we can very easily 
calculate the memory capacity in GiB (2^30 B) as 2\^31/2\^30 = 
2^1 = **2 GiB.**  
- **Memory Clock Frequency**

Found in **\<config.ini\>** (lines 1786-1801)
```
tBURST=5000
tCK=1250
tCL=13750
tRAS=35000
tRCD=13750
tRFC=260000
tRP=13750
```
Found in **\<config.json\>** (lines 91-100)
```
"tBURST": 5000,
"tCK": 1250,
"tCL": 13750,
"tRAS": 35000,
"tRCD": 13750,
"tRFC": 260000,
"tRP": 13750
```
Using the exact same formula that we used to calculate the CPU clock 
frequency, we conclude that the memory clock frequency is equal to 
f = 1/T = 1/1250\*10^-12 = 800\*10^6 = **800 MHz.**  
- **Cache Levels, Size & Associativity**  
	- **Level 1 Instruction Cache (L1I)**  
Found in **\<config.ini\>** (lines 1012-1045)
```
[system.cpu_cluster.cpus.icache]
type=Cache
assoc=3
size=49152
cpu_side=system.cpu_cluster.cpus.icache_port
mem_side=system.cpu_cluster.toL2Bus.cpu_side_ports[0]
```
Found in **\<config.json\>** (lines 91-100)
```
"type": "Cache",
"path": "system.cpu_cluster.cpus.icache",
"assoc": 3,
"size": 49152
```  
	- **Level 1 Data Cache (L1D)**  
Found in **\<config.ini\>** (lines 238-271)
```
[system.cpu_cluster.cpus.dcache]
type=Cache
assoc=2
size=32768
cpu_side=system.cpu_cluster.cpus.dcache_port
mem_side=system.cpu_cluster.toL2Bus.cpu_side_ports[1]
```
Found in **\<config.json\>** (lines 1916-2020)
```
"type": "Cache",
"path": "system.cpu_cluster.cpus.dcache",
"assoc": 2,
"size": 32768
```  
	- **Level 2 Cache (L2)**  
Found in **\<config.ini\>** (lines 1564-1597)
```
[system.cpu_cluster.l2]
type=Cache
assoc=16
size=1048576
cpu_side=system.cpu_cluster.toL2Bus.mem_side_ports[0]
mem_side=system.membus.cpu_side_ports[0]
```
Found in **\<config.json\>** (lines 2140-2244)
```
"type": "Cache",
"path": "system.cpu_cluster.l2",
"assoc": 16,
"size": 1048576
```
Using the same formula that we used to calculate the main memory 
capacity, we can calculate that the sizes of each of the cache types 
(L1I, L1D & L2) are **48 KiB, 32 KiB** and **1 MiB** respectively.  
### [Q2.b] What do the values simSeconds, simTicks, simInsts, simOps & hostInstRate represent?  
**simSeconds** - Total time (in seconds) elapsed in simulation time.  
**simTicks** - Total ticks elapsed in simulation time.  
**simInsts** - Total number of simulated committed instructions.  
**simOps** - Total number of simulated committed operations.  
**hostInstRate** - Rate at which the host system simulates instructions (measured in instructions per second).
### [Q2.c] What is the total amount of committed instructions? Why is simInsts not equal to simOps?  
By examining the \<stats.txt\> file, we can see that **simInsts** has a 
value of **5020,** while **simOps** has a value of **5825,** which 
confirms that these two values are not equal. The reason is that the 
ARM assembly language contains complex instructions that have to be 
broken down into simpler ones in order to be executed. Therefore, while 
the programmer sees a single assembly instruction, the CPU can exexute 
multiple simpler instructions in its place.  
### [Q2.d] How many times were L1D and L2 accessed? How could we calculate the amount of cache accesses if they weren't being reported by the simulator?  
Inside the same \<stats.txt\> file, we find that **L1D** was accessed 
**2161** times, while **L2** was accessed **479** times.  
To estimate cache accesses without the simulator, we could assume that 
for a specific program, the amount of times the L1D cache would be 
accessed would be equal to the amount of **load** type instructions, 
with each access resulting in either a cache hit or a cache miss. For 
the L2 cache on the other hand, we could assume that it is only being 
accessed if the L1D access resulted in a miss, therefore the CPU attempts 
to locate the specific block inside L2.
### [Q3]  
### [Q3.a] We now execute our C program <SumLoop.c> using two different CPU archetypes: MinorCPU and TimingSimpleCPU.  
By examining the two \<stats.txt\> files generated by the simulations, 
we can see that **MinorCPU** took **0.000308** seconds to execute the 
program, while **TimingSimpleCPU** took **0.000611** seconds.