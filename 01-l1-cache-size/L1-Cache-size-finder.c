#include <x86intrin.h>
#include<stdio.h>
#include<stdlib.h>

long read_time(volatile int *p) {
    _mm_lfence();               // wait: finish earlier work
    long start = __rdtsc();     // tick counter now
    _mm_lfence();
    (void)*p;                   // the one read we are timing
    _mm_lfence();               // wait: finish the read
    long end = __rdtsc();
    return end - start;
}

int main()
{
	int sizes[] = {1,8,16,24,32,40,48,56,64,72,80,88,96,104};
	int n_sizes = 14;
	for(int i =0; i<n_sizes; i++)
	{
		int a_size = sizes[i] * 1024 / sizeof(int) + 1;
		int *a = malloc(a_size * sizeof(int));  	
		
		
		long min_first = 1000000;
		long min_last  = 1000000;

		for (int r = 0; r < 1000; r++)
		{
			for (int j = 0; j < a_size; j++)
				a[j] = 1;

			long first = read_time(&a[0]);
			long last  = read_time(&a[a_size - 1]);

			if (first < min_first) min_first = first;
			if (last < min_last)   min_last = last;
		}

		printf("%d KB: first=%ld last=%ld gap=%ld\n",sizes[i], min_first, min_last, min_first - min_last);
		free(a);
	}
	return 0;
}
