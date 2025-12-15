#ifndef SIG_H
#define SIG_H

double hyp(double a, double b);
double avg(double *data, int n);
double var(double *data, int n);
void convolve(const double *signal, int n, const double *kernel, int k, double *out);

#endif
