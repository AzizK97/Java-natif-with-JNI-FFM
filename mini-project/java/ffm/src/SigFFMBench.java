import java.util.Arrays;

public class SigFFMBench {
    static double[] makeRandom(int n) {
        java.util.Random r = new java.util.Random(12345);
        double[] a = new double[n];
        for (int i = 0; i < n; i++) a[i] = r.nextDouble();
        return a;
    }

    public static void main(String[] args) throws Throwable {
        double[] a = makeRandom(10);
        System.loadLibrary("sig"); // ensure libsig.so is on loader path
        System.out.println("mean (ffm): " + SigFFM.mean(a));
        System.out.println("variance (ffm): " + SigFFM.variance(a));
        System.out.println("median (ffm): " + SigFFM.median(a));
        double[] k = {0.25, 0.5, 0.25};
        System.out.println("conv sum: " + Arrays.stream(SigFFM.conv1d(a, k)).sum());

        int n = 100_000;
        double[] big = makeRandom(n);
        // warmup
        for (int i = 0; i < 100; ++i) SigFFM.mean(big);
        long t0 = System.nanoTime();
        double m = SigFFM.mean(big);
        long t1 = System.nanoTime();
        System.out.printf("mean n=%d time_ms=%.3f result=%.12g%n", n, (t1 - t0) / 1e6, m);
    }
}
