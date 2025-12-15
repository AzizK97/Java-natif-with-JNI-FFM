# Mini-project: sig (C library) with JNI and FFM bindings

This repository contains a small signal-processing module implemented in C and two Java interop approaches: JNI and the Foreign Function & Memory (FFM) API (Project Panama, tested on JDK 25). The goal is to compare native, JNI and FFM approaches for a small set of numerical routines.

## What is implemented

C module (`c/`)
- Statistics:
  - mean: `sig_moyenne`
  - variance: `sig_variance` (Welford algorithm)
  - median: `sig_median`
- Filtering:
  - 1D convolution: `sig_conv1d` (naive implementation)
  - moving average: `sig_moving_average` (prefix sums)
- Geometry:
  - 2D distance: `sig_distance_2d`
  - 2D angle: `sig_angle_2d`
  - dot / produit scalaire: `sig_prodsc`

Java JNI (`java/jni/`)
- `SigJNI.java` declares native methods mirroring the C API.
- JNI glue implemented in `java/jni/native/sig_jni.c` and built into `libsigjni.so`.
- A small Java harness (`SigJNIBench`) was used to smoke-test JNI bindings.

Java FFM (`java/ffm/`)
- Manual FFM wrapper `SigFFM.java` (compatible with JDK 25-style FFM API) that performs downcalls to the `libsig.so` functions.
- `SigFFMBench.java` is a small harness to test and time FFM calls.

## Where to find things

Project root: `mini-project/`

- C sources: `c/src/` and header in `c/include/sig.h`
- C build artifacts: `c/lib/libsig.so`, `c/bin/bench_native`
- JNI Java: `java/jni/src/` and native build: `java/jni/native/libsigjni.so`
- FFM Java: `java/ffm/src/` and compiled classes in `java/ffm/build/`

## Build instructions

Prerequisites
- A C toolchain (gcc/clang, make)
- A JDK 17+ (JDK 25 used for FFM testing in this project)

1) Build the C library and native bench

```bash
# from project root (mini-project)
cd c
make all
cd ..
```

This produces `c/lib/libsig.so` and `c/bin/bench_native`.

2) Build JNI glue and Java JNI classes

```bash
# from project root
# (there is a helper script under java/jni/build_jni.sh if needed)
# compile Java classes and generate headers
javac -d java/jni/build java/jni/src/*.java
# run the build script to make libsigjni.so (or follow the script's steps)
sh java/jni/build_jni.sh
```

3) Build FFM Java classes

```bash
# from project root
javac -d java/ffm/build java/ffm/src/*.java
```

## Run / Test

Set the native library search path so the JVM loader can find `libsig.so` and `libsigjni.so`:

```bash
# from project root
export LD_LIBRARY_PATH="$PWD/c/lib:$PWD/java/jni/native:${LD_LIBRARY_PATH:-}"
```

Run native C bench (quick smoke test):

```bash
c/bin/bench_native
```

Run JNI harness (example):

```bash
java -cp java/jni/build --enable-native-access=ALL-UNNAMED SigJNIBench
```

Run FFM harness:

```bash
java --enable-native-access=ALL-UNNAMED -cp java/ffm/build SigFFMBench
```

Notes:
- The `--enable-native-access=ALL-UNNAMED` JVM flag is recommended when using the FFM API on recent JDKs to avoid access warnings.
- If you see `UnsatisfiedLinkError`, verify `libsig.so` exists in `c/lib/` and that `LD_LIBRARY_PATH` is set correctly. Alternatively use `-Djava.library.path=$PWD/c/lib:...`.

## Benchmarking recommendations

For a fair comparison between native C, JNI and FFM:
- Use a warmup phase (JVM JIT warmup) before measuring.
- Run multiple trials (e.g., 30) and report median and standard deviation.
- Keep the same input arrays for all variants to reduce variance.
- Prefer CPU pinning (`taskset`) and disable turbo-like features for consistent results when possible.

A simple harness already exists (`SigJNIBench`, `SigFFMBench`) that times `mean` on a large random array; we can extend those into proper CSV-producing scripts.

## Key implementation notes (short)

- C implementations are intentionally straightforward and readable (e.g., naive conv1d) to keep the focus on interop overhead comparisons.
- JNI layer copies data between Java arrays and native memory using JNI API (NewDoubleArray / GetDoubleArrayElements / ReleaseDoubleArrayElements) following typical patterns.
- FFM wrapper uses direct native memory segments and explicit copies between Java `double[]` and native memory (via `Arena` allocation + per-element writes) to avoid relying on higher-level convenience APIs that differ across JDKs.

## Limitations and future work

- Bench harnesses are minimal. Next steps: implement a unified benchmarking script that runs each variant with the same inputs, collects per-trial timings in CSV and produces summary stats/plots.
- The FFM code is a manual wrapper. Optionally `jextract` can be used to auto-generate bindings which may be cleaner for large APIs.
- More optimized C implementations (SIMD, multi-threading) could be added for throughput comparisons but are outside scope.

## How to present this to the professor

- Show the `c/` folder for the C implementation details.
- Show `java/jni/` and `java/ffm/` for the two interop approaches.
- Run the quick smoke tests listed above to demonstrate functionality.
- If requested, run the fuller benchmark script (we can add this) and attach the CSV/plots.

---
If you want, I can now:
- Add a `bench/run_all.sh` script that runs warmup + N trials for each variant and collects CSVs, or
- Produce a short PDF-ready report with the code pointers and a short analysis template you can fill after running benchmarks.

Which would you like next?
