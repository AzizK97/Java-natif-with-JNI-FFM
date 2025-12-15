#!/usr/bin/env bash
# Simple build helper for JNI glue
# Run from mini-project/java/jni
set -euo pipefail

if [ -z "${JAVA_HOME:-}" ]; then
  echo "Please set JAVA_HOME to your JDK path" >&2
  exit 1
fi

mkdir -p build native

# Compile Java and generate header
javac -h native -d build src/SigJNI.java src/SigJNIBench.java

# Compile JNI C glue
gcc -O3 -fPIC -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" -I"../../c/include" -c native/sig_jni.c -o native/sig_jni.o

# Link JNI shared library, link against libsig (from c/lib)
gcc -shared -o native/libsigjni.so native/sig_jni.o -L../../c/lib -lsig -lm

echo "Built native/libsigjni.so; set LD_LIBRARY_PATH to include java/jni/native and c/lib before running Java." 
