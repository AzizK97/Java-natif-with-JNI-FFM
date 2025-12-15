#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "sig.h"

/* simple CLI: bench_native [size] [op]
 * op: all | mean | var | median | conv | movavg | dot | geo
 */

static double *make_random(size_t n) {
    double *a = malloc(n * sizeof(double));
    if (!a) return NULL;
    for (size_t i = 0; i < n; ++i) a[i] = (double)rand() / (double)RAND_MAX;
    return a;
}

static double elapsed_ms(struct timespec start, struct timespec stop) {
    return (stop.tv_sec - start.tv_sec) * 1000.0 + (stop.tv_nsec - start.tv_nsec) / 1e6;
}

int main(int argc, char **argv) {
    size_t n = 100000;
    const char *op = "all";
    if (argc >= 2) n = (size_t)atoll(argv[1]);
    if (argc >= 3) op = argv[2];

    printf("size=%zu op=%s\n", n, op);
    srand(12345);

    double *a = make_random(n);
    double *b = make_random(n);
    if (!a || !b) {
        fprintf(stderr, "alloc failed\n");
        return 1;
    }

    struct timespec t0, t1;
    if (strcmp(op, "all") == 0 || strcmp(op, "mean") == 0) {
        clock_gettime(CLOCK_MONOTONIC, &t0);
    double m = sig_moyenne(a, n);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("mean = %.12g  time_ms=%.3f\n", m, elapsed_ms(t0, t1));
    }

    if (strcmp(op, "all") == 0 || strcmp(op, "var") == 0) {
        clock_gettime(CLOCK_MONOTONIC, &t0);
        double v = sig_variance(a, n);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("variance = %.12g  time_ms=%.3f\n", v, elapsed_ms(t0, t1));
    }

    if (strcmp(op, "all") == 0 || strcmp(op, "median") == 0) {
        double med;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        int rc = sig_median(a, n, &med);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("median rc=%d = %.12g  time_ms=%.3f\n", rc, med, elapsed_ms(t0, t1));
    }

    if (strcmp(op, "all") == 0 || strcmp(op, "conv") == 0) {
        double kernel[] = {0.25, 0.5, 0.25};
        size_t k = sizeof(kernel) / sizeof(kernel[0]);
        double *out = malloc(n * sizeof(double));
        clock_gettime(CLOCK_MONOTONIC, &t0);
        int rc = sig_conv1d(a, n, kernel, k, out);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        double sum = 0.0;
        for (size_t i = 0; i < n; ++i) sum += out[i];
        printf("conv rc=%d sum=%.12g  time_ms=%.3f\n", rc, sum, elapsed_ms(t0, t1));
        free(out);
    }

    if (strcmp(op, "all") == 0 || strcmp(op, "movavg") == 0) {
        size_t window = 11;
        double *out = malloc(n * sizeof(double));
        clock_gettime(CLOCK_MONOTONIC, &t0);
        int rc = sig_moving_average(a, n, window, out);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        double sum = 0.0;
        for (size_t i = 0; i < n; ++i) sum += out[i];
        printf("movavg rc=%d sum=%.12g  time_ms=%.3f\n", rc, sum, elapsed_ms(t0, t1));
        free(out);
    }

    if (strcmp(op, "all") == 0 || strcmp(op, "dot") == 0) {
        clock_gettime(CLOCK_MONOTONIC, &t0);
    double d = sig_prodsc(a, b, n);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("dot = %.12g  time_ms=%.3f\n", d, elapsed_ms(t0, t1));
    }

    if (strcmp(op, "all") == 0 || strcmp(op, "geo") == 0) {
        double x1 = 0.0, y1 = 0.0, x2 = 1.0, y2 = 1.0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        double dist = sig_distance_2d(x1, y1, x2, y2);
        double ang = sig_angle_2d(x1, y1, x2, y2);
        clock_gettime(CLOCK_MONOTONIC, &t1);
        printf("dist=%.12g ang=%.12g time_ms=%.3f\n", dist, ang, elapsed_ms(t0, t1));
    }

    free(a);
    free(b);
    return 0;
}