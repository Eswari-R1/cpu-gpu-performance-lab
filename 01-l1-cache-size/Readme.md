# Finding my laptop's L1 data cache size with C

Hi there! Thank you for taking the time to read this.

You may be wondering: why write a C program for this? On Linux, `lscpu -C` simply
tells you. But I think some things are meant to be learnt in a different way,
so we get the actual essence out of them.

*(Thanks to Claude for teaching me and helping me implement this. I wouldn't have
known about the `read_time()` function, which is for Intel and AMD CPUs.)*

## Problem

How can we find the L1 data cache (L1d) size with a C program?

## Expected value
<img width="580" height="210" alt="image" src="https://github.com/user-attachments/assets/24c07602-0e1b-4610-ac9b-e83fb016331e" />

- Task Manager shows 320 KB of L1 in total, for 4 cores.
- Per core: 320 / 4 = 80 KB.
- This is shared by two caches: L1d (data) and L1i (instructions).
- Windows reports 48 KB of L1d per core, which leaves 32 KB for L1i.

So the program should find about **48 KB**.

## The idea

- If the array **fits** in L1d, the first and last elements are both in the cache.
  Both reads are fast.
- If the array is **bigger** than L1d, the first element gets pushed out. Reading
  it is slower, but the last one is still fast.

So the size where the first element becomes slower is the L1d size.

## Steps

1. Assume different L1d sizes: 1 KB, then 8 KB to 104 KB in steps of 8.
2. For each size, create an integer array of that size + 1 extra int.
   Example: 16 KB = 4 * 1024 ints, so the array has 4 * 1024 + 1 ints.
3. Fill the whole array with 1s. If it doesn't fit in L1d, the 64-byte cache line
   holding the first element is pushed out.
4. Read the first element, then the last one, and count the CPU ticks for each.
5. Repeat steps 3 and 4 1000 times and keep the smallest values, because noise from
   the OS mostly makes a read look slower.
6. Compare the gap (first - last) for all sizes.

## How to run

```
gcc -O1 -Wall -msse2 L1-Cache-size-finder.c -o L1-Cache-size-finder
.\L1-Cache-size-finder
```

## Results

```
  1 KB: first=36 last=34 gap=2
  8 KB: first=40 last=38 gap=2
 16 KB: first=36 last=34 gap=2
 24 KB: first=36 last=34 gap=2
 32 KB: first=36 last=34 gap=2
 40 KB: first=36 last=34 gap=2
 48 KB: first=42 last=34 gap=8   <-- the gap starts here
 56 KB: first=38 last=34 gap=4
 64 KB: first=42 last=34 gap=8
 72 KB: first=38 last=34 gap=4
 80 KB: first=42 last=34 gap=8
 88 KB: first=42 last=34 gap=8
 96 KB: first=42 last=34 gap=8
104 KB: first=42 last=34 gap=8
```

The gap is 2 up to 40 KB and grows from 48 KB, so my L1d is about **48 KB**.

## What I got wrong at first

- I thought one program could use all 320 KB. But that is the total for all cores.
- I thought reading the first element would push out the last one, so both reads
  would be slow. But only one old line is pushed out. The last element was used
  recently, so it stays.

## Limits

- Sizes go up in steps of 8 KB, so the answer is approximate.
- The gap moves between 4 and 8 after 48 KB. I think the first element sometimes
  survives in the cache, and keeping the smallest value picks those lucky rounds.
