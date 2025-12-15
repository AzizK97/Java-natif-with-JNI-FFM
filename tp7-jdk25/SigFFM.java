package eniso;

import java.lang.foreign.*;
import java.util.Arrays;

public class SigFFM {
//	public static void main(String[] args){
		double[] data = {1,2,3,4,5};
		double[] signal = {1,2,3,4,5};
		double[] kernel = {1,1};

		System.loadLibrary("sig");
		Linker linker = Linker.nativeLinker();
		SymbolLookup lookup = SymbolLookup.loaderLookup();

		try (Arena arena = Arena.ofConfined()) {
			MemorySegment seg = arena.allocateArray(ValueLayout.JAVA_DOUBLE, data);

			MethodHandle mh = linker.downcallHandle(
				lookup.find("avg").orElseThrow(),
				FunctionDescriptor.of(ValueLayout.JAVA_DOUBLE,
						ValueLayout.ADDRESS, ValueLayout.JAVA_INT)
			);
			double avg = (double) mh.invoke(seg, data.length);
			System.out.println("avg = " + avg);
		}

		try (Arena arena = Arena.ofConfined()) {
			var s = arena.allocateArray(ValueLayout.JAVA_DOUBLE, signal);
			var k = arena.allocateArray(ValueLayout.JAVA_DOUBLE, kernel);
			var out = arena.allocateArray(ValueLayout.JAVA_DOUBLE, signal.length);

			MethodHandle mh = linker.downcallHandle(
				lookup.find("convolve").orElseThrow(),
				FunctionDescriptor.ofVoid(
					ValueLayout.ADDRESS, ValueLayout.JAVA_INT,
					ValueLayout.ADDRESS, ValueLayout.JAVA_INT,
					ValueLayout.ADDRESS
				)
			);
			mh.invoke(s, signal.length, k, kernel.length, out);

			double[] res = out.toArray(ValueLayout.JAVA_DOUBLE);
			System.out.println(Arrays.toString(res));
		}
//	}
}
