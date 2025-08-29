# JSON Benchmarking Results

Small benchmarking program testing various C/C++ JSON libraries, using Google
Benchmark for the scaffolding.

A sample data file is included from `pret/pokeplatinum`. This data file is
loaded into memory as a complete string. Each library is asked to parse the
file, then access a random top-level field a specified number of times (default:
`1000`).

## Results

```text
Run on (16 X 4426.17 MHz CPU s)
CPU Caches:
  L1 Data 32 KiB (x8)
  L1 Instruction 32 KiB (x8)
  L2 Unified 512 KiB (x8)
  L3 Unified 16384 KiB (x2)
Load Average: 3.36, 1.30, 0.76

---------------------------------------------------------
Benchmark               Time             CPU   Iterations
---------------------------------------------------------
read_cJSON         614510 ns       612466 ns         1156
read_nlohmann     3356448 ns      3345490 ns          210
read_rapidjson      95902 ns        95582 ns         7339
read_simdjson     3116520 ns      3106954 ns          225
read_yyjson         87372 ns        87099 ns         8023
```
