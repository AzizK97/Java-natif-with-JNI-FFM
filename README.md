TP7 — Java native interop (JNI & FFM) and C mini-project
=====================================

This folder collects the materials and exercises for TP7: implementing a small signal-processing C library and exposing it to Java using two approaches — JNI and the Foreign Function & Memory (FFM) API (Project Panama). The `mini-project/` subfolder contains the main deliverable used for demonstration and benchmarking. Two other example folders (JDK-specific) are supplied for reference.

Top-level layout
----------------
- `mini-project/` — the main project you should inspect and run. Contains:
  - `c/` — the C module (header, implementation, Makefile), built shared lib and native bench:
    - `c/include/sig.h` — C public API
    - `c/src/sig.c`, `c/src/bench_native.c` — implementation + native bench CLI
    - `c/lib/libsig.so` — built shared library (after `make`)
    - `c/bin/bench_native` — native bench executable (after `make`)
  - `java/jni/` — JNI Java classes, native glue, and build helper
    - `java/jni/src/` — Java sources declaring native methods and harness
    - `java/jni/native/` — JNI C glue and built `libsigjni.so`
  - `java/ffm/` — manual FFM (Project Panama) wrapper and bench
    - `java/ffm/src/` — `SigFFM.java` (FFM wrapper), `SigFFMBench.java` (bench), compiled classes under `java/ffm/build/`
  - `README.md` — (inside `mini-project`) short instructions for building and running the mini-project (smoke tests)

- `tp7-jdk25/` — example code that uses JDK 25 features 
- `tp7-jdk8/` — JNI example and legacy code for JDK 8 build/reference

What the mini-project implements (high level)
---------------------------------------------
C library (`sig`) provides:
- Statistics: mean, variance, median
- Filtering: 1D convolution, moving-average filter
- Geometry: 2D distance, 2D angle, dot product (produit scalaire)

Interop implementations:
- JNI: classical JNI glue exposing the C API to Java via native methods. Works across many JVM versions.
- FFM: a manual Project Panama wrapper (tested on JDK 25). Uses native downcalls and memory segments.

Quick start (recommended)
-------------------------
Prerequisites
- Unix-like OS (Linux recommended for benchmarking)
- C toolchain: `gcc`/`clang`, `make`
- JDK 17+ (JDK 25 used for FFM in this repo; JNI parts work with older JDKs too)

From the repository root (`tp7/`):

1) Build the C library and native bench

```bash
cd mini-project/c
make all
cd ../..
```

This creates `mini-project/c/lib/libsig.so` and `mini-project/c/bin/bench_native`.

2) Build Java parts

- JNI Java + build JNI glue (helper script available):

```bash
javac -d mini-project/java/jni/build mini-project/java/jni/src/*.java
sh mini-project/java/jni/build_jni.sh
```

- FFM Java

```bash
javac -d mini-project/java/ffm/build mini-project/java/ffm/src/*.java
```

3) Set the native library path and run smoke tests

```bash
# from repository root
export LD_LIBRARY_PATH="$PWD/mini-project/c/lib:$PWD/mini-project/java/jni/native:${LD_LIBRARY_PATH:-}"

# Native C smoke test
mini-project/c/bin/bench_native

# JNI harness
java --enable-native-access=ALL-UNNAMED -cp mini-project/java/jni/build SigJNIBench

# FFM harness (Project Panama)
java --enable-native-access=ALL-UNNAMED -cp mini-project/java/ffm/build SigFFMBench
```

Notes: `--enable-native-access=ALL-UNNAMED` is recommended when using FFM with recent JDKs to avoid native access warnings; it does not affect JNI usage but is harmless.

Benchmarking (advice)
---------------------
- Use warmups to let the JVM JIT compile code before measuring.
- Run multiple trials (e.g., 30) and report median + stddev.
- Keep input data identical across variants to reduce variance.
- For more advanced profiling use `perf stat` (Linux) and `hyperfine` for micro-benchmarks.

Status and remaining tasks
--------------------------
- C library implemented and compiled (shared lib and native bench present).
- JNI bindings implemented and built; JNI harness smoke-tested.
- FFM wrapper implemented (adjusted for JDK 25) and bench smoke-tested.
- Next recommended work (optional):
  - Add an automated benchmark script that runs native, JNI and FFM variants with warmup and collects CSV results.
  - Run detailed measurements (hyperfine/perf) and produce an analysis report comparing latency, overhead, copying behavior, and developer ergonomics.

What to show the professor
--------------------------
- Point them to `mini-project/` for the full implementation and quick demonstration steps.
- Show `mini-project/c/` for the algorithms and `mini-project/java/{jni,ffm}` for the interop approaches.
- Run the smoke tests above live or provide the CSVs/plots if you run the benchmarks beforehand.

If you want, I can now:
- Add `mini-project/bench/run_all.sh` which runs warmup + N trials for each variant and writes CSVs, or
- Produce a short analysis template (Markdown) that you can fill with measured results and conclusions.

Which would you like me to do next?
