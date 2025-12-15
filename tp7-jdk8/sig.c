#include <stdio.h>
#include <math.h>

double hyp(double a, double b) {
	return sqrt(a*a + b*b);
}

double avg(double *data, int n) {
	double s = 0;
	for(int i=0;i<n;i++) s += data[i];
	return s / n;
}

double var(double *data, int n) {
	double m = avg(data, n);
	double s = 0;
	for(int i=0;i<n;i++) {
		double d = data[i] - m;
		s += d * d;
	}
	return s / n;
}

void convolve(const double *signal, int n,
		const double *kernel, int k,
		double *out) {
	for (int i = 0; i < n; i++) {
		double s = 0;
		for (int j = 0; j < k; j++) {
			int idx = i - j;
			if (idx >= 0)
				s += signal[idx] * kernel[j];
		}
		out[i] = s;
	}
}
