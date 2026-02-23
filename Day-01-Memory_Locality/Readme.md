Core Systems Lab – Week 1: Performance & Hardware Awareness
Objective

This repository explores fundamental hardware-level realities that impact software performance. The goal is to build systems-level thinking beyond writing code for correctness.

Topics Covered
1. Memory Locality

Sequential memory access is significantly faster than random access due to cache line behavior and hardware prefetching.

Key Learning:

CPU cache operates in cache lines (typically 64 bytes).

Contiguous memory improves spatial locality.

Pointer-heavy structures cause cache misses.

2. False Sharing

When multiple threads modify variables located on the same cache line, performance degrades due to cache coherency traffic.

Key Learning:

Modern CPUs maintain cache coherence.

alignas(64) prevents two variables sharing a cache line.

Multithreaded performance is often limited by memory, not CPU.

3. Branch Prediction

Predictable branches are optimized by hardware. Random branches cause pipeline flushes and performance degradation.

Key Learning:

Misprediction costs 10–20+ cycles.

Tight loops with unpredictable branches slow down.

Data layout can reduce branch dependency.

4. Allocation Cost

Heap allocation is significantly slower than stack allocation due to:

System allocator overhead

Metadata management

Possible synchronization

Key Learning:

Avoid allocations in hot paths.

Use object pools in high-performance systems.

Why This Matters

These concepts directly impact:

Database engines

Game engines

High-frequency trading systems

Compilers

Networking stacks

Enterprise systems at scale

Understanding these hardware costs enables:

Better architecture decisions

Performance debugging

Efficient parallel systems

Scalable design