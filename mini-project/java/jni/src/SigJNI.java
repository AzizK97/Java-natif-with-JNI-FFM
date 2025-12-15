package jni;

public final class SigJNI {
   static {
      System.loadLibrary("sigjni");
   }

   private SigJNI() {}

   public static native double mean(double[] data);
   public static native double variance(double[] data);
   public static native double median(double[] data);

   public static native double[] conv1d(double[] input, double[] kernel);
   public static native double[] movingAverage(double[] input, int window);

   public static native double distance2d(double x1, double y1, double x2, double y2);
   public static native double angle2d(double x1, double y1, double x2, double y2);
   public static native double dot(double[] a, double[] b);
}
