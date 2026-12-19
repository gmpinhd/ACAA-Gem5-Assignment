
/* This program calculates the sum of the positive integers ranging from 1 to N in a recursive way. */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv)
{
    unsigned int N = strtoul(argv[1], NULL, 10);
    unsigned int Sum = 0;
    printf("Calculating Sum Recursively ...\n");
    for (unsigned int i = 1; i < (N + 1); i++)
    {
        Sum += i;
    }
    printf("Calculation Completed.\nSum = %u\nN = %u\n", Sum, N);
    return 0;
}