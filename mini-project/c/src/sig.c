#include "sig.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>

/* Stastitiques */

double sig_moyenne(const double *data, size_t n) {
    if (n == 0 || data == NULL) return NAN;
    double moy = 0.0;
    size_t i;
    for (i = 0; i < n; ++i) {
        double x = data[i];
        moy += (x - moy) / (double)(i + 1);
    }
    return moy;
}


double sig_variance(const double *data, size_t n) {
    if (n == 0 || data == NULL) return NAN;
    double moy = 0.0;
    double M2 = 0.0;
    size_t i;
    for (i = 0; i < n; ++i) {
        double x = data[i];
        double delta = x - moy;
        moy += delta / (double)(i + 1);
        M2 += delta * (x - moy);
    }
    return M2 / (double)n;
}

static int cmp_double(const void *pa, const void *pb) {
    double a = *(const double*)pa;
    double b = *(const double*)pb;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int sig_median(const double *data, size_t n, double *out) {
    if (out == NULL) return SIG_EINVAL;
    if (n == 0 || data == NULL) {
        *out = NAN;
        return SIG_EINVAL;
    }
    double *tmp = (double*)malloc(n * sizeof(double));
    if (!tmp) return SIG_ENOMEM;
    memcpy(tmp, data, n * sizeof(double));
    qsort(tmp, n, sizeof(double), cmp_double);
    if (n % 2 == 1) {
        *out = tmp[n / 2];
    } else {
        *out = 0.5 * (tmp[n/2 - 1] + tmp[n/2]);
    }
    free(tmp);
    return SIG_SUCCESS;
}

/* Filtrage */

int sig_conv1d(const double *input, size_t n,
               const double *kernel, size_t k,
               double *output) {
    if (input == NULL || kernel == NULL || output == NULL) return SIG_EINVAL;
    if (k == 0) return SIG_EINVAL;
    if (n == 0) return SIG_SUCCESS; /* nothing to do */

    ssize_t kcenter = (ssize_t)(k / 2);
    size_t i, j;
    for (i = 0; i < n; ++i) {
        double sum = 0.0;
        for (j = 0; j < k; ++j) {
            ssize_t idx = (ssize_t)i + (ssize_t)j - kcenter;
            if (idx < 0 || (size_t)idx >= n) continue; /* zero padding */
            sum += input[idx] * kernel[j];
        }
        output[i] = sum;
    }
    return SIG_SUCCESS;
}

int sig_moving_average(const double *input, size_t n, size_t window, double *output) {
    if (input == NULL || output == NULL) return SIG_EINVAL;
    if (window == 0) return SIG_EINVAL;
    if (n == 0) return SIG_SUCCESS;

    /* sommes préfixes */
    double *ps = (double*)malloc((n + 1) * sizeof(double));
    if (!ps) return SIG_ENOMEM;
    ps[0] = 0.0;
    for (size_t i = 0; i < n; ++i) ps[i + 1] = ps[i] + input[i];

    ssize_t half = (ssize_t)(window / 2);
    for (size_t i = 0; i < n; ++i) {
        ssize_t start = (ssize_t)i - half;
        ssize_t end = start + (ssize_t)window - 1;
        if (start < 0) start = 0;
        if (end >= (ssize_t)(n - 1)) end = (ssize_t)(n - 1);
        size_t s = (size_t)start;
        size_t e = (size_t)end;
        double sum = ps[e + 1] - ps[s];
        output[i] = sum / (double)(e - s + 1);
    }

    free(ps);
    return SIG_SUCCESS;
}

/* Géométrie */

double sig_distance_2d(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return hypot(dx, dy);
}

double sig_angle_2d(double x1, double y1, double x2, double y2) {
    double dx = x2 - x1;
    double dy = y2 - y1;
    return atan2(dy, dx);
}

double sig_dot(const double *a, const double *b, size_t n) {
    if (n == 0 || a == NULL || b == NULL) return NAN;
    double sum = 0.0;
    for (size_t i = 0; i < n; ++i) sum += a[i] * b[i];
    return sum;
}

/* compatibility wrapper for header name sig_prodsc */
double sig_prodsc(const double *a, const double *b, size_t n) {
    return sig_dot(a, b, n);
}