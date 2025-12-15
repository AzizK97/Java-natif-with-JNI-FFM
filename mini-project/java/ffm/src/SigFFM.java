import java.lang.foreign.*;
import java.lang.invoke.MethodHandle;
import java.lang.foreign.ValueLayout;
public class SigFFM {
    private static final Linker LINKER = Linker.nativeLinker();
    private static final SymbolLookup LOOKUP = SymbolLookup.loaderLookup();

    private static MemorySegment segmentFromArray(Arena arena, double[] arr) {
        if (arr == null) return MemorySegment.NULL;
        MemorySegment seg = arena.allocate((long) arr.length * Double.BYTES);
        for (int i = 0; i < arr.length; i++) {
            seg.set(ValueLayout.JAVA_DOUBLE, (long) i * Double.BYTES, arr[i]);
        }
        return seg;
    }

    // mean -> double sig_moyenne(const double* data, size_t n)
    public static double mean(double[] data) throws Throwable {
        try (Arena arena = Arena.ofConfined()) {
            MemorySegment seg = segmentFromArray(arena, data);
            MethodHandle mh = LINKER.downcallHandle(
                LOOKUP.find("sig_moyenne").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE, ValueLayout.ADDRESS, ValueLayout.JAVA_LONG)
            );
            return (double) mh.invoke(seg, (long) data.length);
        }
    }

    // variance -> double sig_variance(const double*, size_t)
    public static double variance(double[] data) throws Throwable {
        try (Arena arena = Arena.ofConfined()) {
            MemorySegment seg = segmentFromArray(arena, data);
            MethodHandle mh = LINKER.downcallHandle(
                LOOKUP.find("sig_variance").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE, ValueLayout.ADDRESS, ValueLayout.JAVA_LONG)
            );
            return (double) mh.invoke(seg, (long) data.length);
        }
    }

    // median -> int sig_median(const double*, size_t, double* out)
    public static double median(double[] data) throws Throwable {
        try (Arena arena = Arena.ofConfined()) {
            MemorySegment seg = segmentFromArray(arena, data);
            MemorySegment outSeg = arena.allocate(Double.BYTES);
            MethodHandle mh = LINKER.downcallHandle(
                LOOKUP.find("sig_median").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS, ValueLayout.JAVA_LONG, ValueLayout.ADDRESS)
            );
            int rc = (int) mh.invoke(seg, (long) data.length, outSeg);
            if (rc != 0) throw new RuntimeException("sig_median failed: rc=" + rc);
            return outSeg.get(ValueLayout.JAVA_DOUBLE, 0);
        }
    }

    // conv1d -> int sig_conv1d(const double* input, size_t n, const double* kernel, size_t k, double* output)
    public static double[] conv1d(double[] input, double[] kernel) throws Throwable {
        int n = input.length;
        int k = kernel.length;
        try (Arena arena = Arena.ofConfined()) {
            MemorySegment s = segmentFromArray(arena, input);
            MemorySegment ker = segmentFromArray(arena, kernel);
            MemorySegment outSeg = arena.allocate((long) n * Double.BYTES);
            MethodHandle mh = LINKER.downcallHandle(
                LOOKUP.find("sig_conv1d").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_INT,
                    ValueLayout.ADDRESS, ValueLayout.JAVA_LONG,
                    ValueLayout.ADDRESS, ValueLayout.JAVA_LONG,
                    ValueLayout.ADDRESS)
            );
            int rc = (int) mh.invoke(s, (long) n, ker, (long) k, outSeg);
            if (rc != 0) throw new RuntimeException("sig_conv1d failed: rc=" + rc);
            double[] out = new double[n];
            for (int i = 0; i < n; i++) out[i] = outSeg.get(ValueLayout.JAVA_DOUBLE, (long) i * Double.BYTES);
            return out;
        }
    }

    // moving average -> int sig_moving_average(const double* input, size_t n, size_t window, double* output)
    public static double[] movingAverage(double[] input, int window) throws Throwable {
        int n = input.length;
        try (Arena arena = Arena.ofConfined()) {
            MemorySegment s = segmentFromArray(arena, input);
            MemorySegment outSeg = arena.allocate((long) n * Double.BYTES);
            MethodHandle mh = LINKER.downcallHandle(
                LOOKUP.find("sig_moving_average").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_INT, ValueLayout.ADDRESS, ValueLayout.JAVA_LONG, ValueLayout.JAVA_LONG, ValueLayout.ADDRESS)
            );
            int rc = (int) mh.invoke(s, (long) n, (long) window, outSeg);
            if (rc != 0) throw new RuntimeException("sig_moving_average failed: rc=" + rc);
            double[] out = new double[n];
            for (int i = 0; i < n; i++) out[i] = outSeg.get(ValueLayout.JAVA_DOUBLE, (long) i * Double.BYTES);
            return out;
        }
    }

    // distance and angle
    public static double distance2d(double x1, double y1, double x2, double y2) throws Throwable {
        MethodHandle mh = LINKER.downcallHandle(
            LOOKUP.find("sig_distance_2d").orElseThrow(),
            FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE, ValueLayout.JAVA_DOUBLE, ValueLayout.JAVA_DOUBLE, ValueLayout.JAVA_DOUBLE)
        );
        return (double) mh.invoke(x1, y1, x2, y2);
    }

    public static double angle2d(double x1, double y1, double x2, double y2) throws Throwable {
        MethodHandle mh = LINKER.downcallHandle(
            LOOKUP.find("sig_angle_2d").orElseThrow(),
            FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE, ValueLayout.JAVA_DOUBLE, ValueLayout.JAVA_DOUBLE, ValueLayout.JAVA_DOUBLE)
        );
        return (double) mh.invoke(x1, y1, x2, y2);
    }

    // dot / prodsc -> double sig_prodsc(const double* a, const double* b, size_t n)
    public static double dot(double[] a, double[] b) throws Throwable {
        if (a.length != b.length) throw new IllegalArgumentException("length mismatch");
        try (Arena arena = Arena.ofConfined()) {
            MemorySegment ma = segmentFromArray(arena, a);
            MemorySegment mb = segmentFromArray(arena, b);
            MethodHandle mh = LINKER.downcallHandle(
                LOOKUP.find("sig_prodsc").orElseThrow(),
                FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE, ValueLayout.ADDRESS, ValueLayout.ADDRESS, ValueLayout.JAVA_LONG)
            );
            return (double) mh.invoke(ma, mb, (long) a.length);
        }
    }
}
