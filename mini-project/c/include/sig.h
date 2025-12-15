#ifndef SIG_H
#define SIG_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
    #endif

    /* Error codes */
    #define SIG_SUCCESS 0
    #define SIG_EINVAL  1
    #define SIG_ENOMEM  2

    /* Statistiques */
    double sig_moyenne(const double *data, size_t n);          
    double sig_variance(const double *data, size_t n);      
    int    sig_median(const double *data, size_t n, double *out); 

    /* Filtrage */
    int sig_conv1d(const double *input, size_t n,
                   const double *kernel, size_t k,
                   double *output);

    int sig_moving_average(const double *input, size_t n, size_t window, double *output);

    /* Géométrie */
    double sig_distance_2d(double x1, double y1, double x2, double y2);
    double sig_angle_2d(double x1, double y1, double x2, double y2); 
    double sig_prodsc(const double *a, const double *b, size_t n); 

    #ifdef __cplusplus
}
#endif

#endif 