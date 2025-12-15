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
