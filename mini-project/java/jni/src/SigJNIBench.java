package jni;

import java.util.Random;
import java.util.Arrays;

public class SigJNIBench {
    static double[] makeRandom(int n) {
        Random r = new Random(12345);
        double[] a = new double[n];
        for (int i = 0; i < n; i++) a[i] = r.nextDouble();
        return a;
    }

    static void simpleTest() {
        double[] a = makeRandom(10);
        System.out.println("mean (jni): " + SigJNI.mean(a));
        System.out.println("variance (jni): " + SigJNI.variance(a));
        System.out.println("median (jni): " + SigJNI.median(a));
        double[] k = {0.25, 0.5, 0.25};
        System.out.println("conv sum: " + Arrays.stream(SigJNI.conv1d(a, k)).sum());
    }

    static void bench(int n) {
        double[] a = makeRandom(n);
        double[] b = makeRandom(n);
        // warmup
        for (int i = 0; i < 200; i++) SigJNI.mean(a);
        long t0 = System.nanoTime();
        double m = SigJNI.mean(a);
        long t1 = System.nanoTime();
        System.out.printf("mean n=%d time_ms=%.3f result=%.12g%n", n, (t1 - t0) / 1e6, m);
    }

    public static void main(String[] args) {
        simpleTest();
        bench(100_000);
    }
}