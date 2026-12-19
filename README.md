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