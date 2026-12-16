# FPGA HLS Accelerators

Independent engineering experiments in C++ and high-level synthesis, inspired by current MSc studies at UC3M. The goal is to compare correctness, latency, throughput and resource costs rather than simply collect source files.

## Experiment 01 — unsigned integer square root

Given a 32-bit unsigned integer x, compute r = floor(sqrt(x)). A restoring algorithm consumes two radicand bits per iteration and constructs one root bit. Sixteen iterations cover the full input range.

Two C++ versions are available: a loop-based baseline and a variant with an HLS unroll directive. Unrolling is a synthesis request, not evidence of lower latency or higher throughput.

- [Algorithm](experiments/isqrt/isqrt.cpp)
- [Host verification](experiments/isqrt/test_isqrt.cpp)
- [Draft synthesis script](experiments/isqrt/synthesize.tcl)

### Reproduce the software check

```bash
cd experiments/isqrt
g++ -std=c++17 -O2 -Wall -Wextra -Wno-unknown-pragmas isqrt.cpp test_isqrt.cpp -o test_isqrt
./test_isqrt
```

Initial host execution: **PASS — 296,608 input checks**, including values around every representable perfect square, the maximum uint32 value and 100,000 seeded random inputs. Both implementations agreed and satisfied r² ≤ x < (r+1)². This is a functional host test, not a timing or FPGA benchmark.

### FPGA synthesis plan

The supplied Tcl script is an unexecuted starting point for Vitis HLS, with an example Zynq-7020 part and 10 ns clock target. Verify tool version and device before running. Compare reports for the two tops, then add a deliberately pipelined architecture if useful.

| Metric | Iterative | Unrolled |
| --- | --- | --- |
| Host correctness | Pass | Pass |
| HLS latency | Pending | Pending |
| Initiation interval | Pending | Pending |
| LUT / FF / DSP / BRAM | Pending | Pending |
| Achieved clock period | Pending | Pending |

Next: HLS C simulation, synthesis, RTL cosimulation, inspect schedule and reports, and record tool/part details. No physical FPGA implementation has been verified.

## Status and provenance

This initial reference experiment and documentation were prepared with AI assistance for study and review. They are independent starter material, not copied coursework or a claim of completed personal research. Extend and validate the design before presenting it as an independently developed result.
