#include <jni.h>
#include <stdlib.h>
#include <string.h>
#include "sig.h"

#define PACKAGE "jni" /* Java package name used in SigJNI.java */

/* Helper to throw RuntimeException with message */
static void throw_runtime(JNIEnv *env, const char *msg) {
    jclass ex = (*env)->FindClass(env, "java/lang/RuntimeException");
    if (ex) (*env)->ThrowNew(env, ex, msg);
}

/* mean(double[]) */
JNIEXPORT jdouble JNICALL Java_jni_SigJNI_mean(JNIEnv *env, jclass cls, jdoubleArray arr) {
    if (arr == NULL) {
        throw_runtime(env, "data array is null");
        return 0.0;
    }
    jsize n = (*env)->GetArrayLength(env, arr);
    jdouble *elems = (*env)->GetPrimitiveArrayCritical(env, arr, NULL);
    if (elems == NULL) { throw_runtime(env, "GetPrimitiveArrayCritical failed"); return 0.0; }
    double res = sig_mean((const double*)elems, (size_t)n);
    (*env)->ReleasePrimitiveArrayCritical(env, arr, elems, JNI_ABORT);
    if (isnan(res)) {
        throw_runtime(env, "mean: invalid input or zero length");
        return 0.0;
    }
    return (jdouble)res;
}

/* variance(double[]) */
JNIEXPORT jdouble JNICALL Java_jni_SigJNI_variance(JNIEnv *env, jclass cls, jdoubleArray arr) {
    if (arr == NULL) { throw_runtime(env, "data array is null"); return 0.0; }
    jsize n = (*env)->GetArrayLength(env, arr);
    jdouble *elems = (*env)->GetPrimitiveArrayCritical(env, arr, NULL);
    if (elems == NULL) { throw_runtime(env, "GetPrimitiveArrayCritical failed"); return 0.0; }
    double res = sig_variance((const double*)elems, (size_t)n);
    (*env)->ReleasePrimitiveArrayCritical(env, arr, elems, JNI_ABORT);
    if (isnan(res)) { throw_runtime(env, "variance: invalid input or zero length"); return 0.0; }
    return (jdouble)res;
}

/* median(double[]) -> double */
JNIEXPORT jdouble JNICALL Java_jni_SigJNI_median(JNIEnv *env, jclass cls, jdoubleArray arr) {
    if (arr == NULL) { throw_runtime(env, "data array is null"); return 0.0; }
    jsize n = (*env)->GetArrayLength(env, arr);
    jdouble *elems = (*env)->GetPrimitiveArrayCritical(env, arr, NULL);
    if (elems == NULL) { throw_runtime(env, "GetPrimitiveArrayCritical failed"); return 0.0; }
    double out;
    int rc = sig_median((const double*)elems, (size_t)n, &out);
    (*env)->ReleasePrimitiveArrayCritical(env, arr, elems, JNI_ABORT);
    if (rc != SIG_SUCCESS) {
        throw_runtime(env, "median failed");
        return 0.0;
    }
    return (jdouble)out;
}

/* conv1d -> double[] */
JNIEXPORT jdoubleArray JNICALL Java_jni_SigJNI_conv1d(JNIEnv *env, jclass cls, jdoubleArray jinput, jdoubleArray jkernel) {
    if (jinput == NULL || jkernel == NULL) { throw_runtime(env, "null array"); return NULL; }
    jsize n = (*env)->GetArrayLength(env, jinput);
    jsize k = (*env)->GetArrayLength(env, jkernel);
    jdouble *input = (*env)->GetPrimitiveArrayCritical(env, jinput, NULL);
    jdouble *kernel = (*env)->GetPrimitiveArrayCritical(env, jkernel, NULL);
    if (input == NULL || kernel == NULL) {
        if (input) (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT);
        if (kernel) (*env)->ReleasePrimitiveArrayCritical(env, jkernel, kernel, JNI_ABORT);
        throw_runtime(env, "GetPrimitiveArrayCritical failed");
        return NULL;
    }
    jdoubleArray out = (*env)->NewDoubleArray(env, n);
    if (out == NULL) {
        (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT);
        (*env)->ReleasePrimitiveArrayCritical(env, jkernel, kernel, JNI_ABORT);
        throw_runtime(env, "NewDoubleArray failed");
        return NULL;
    }
    jdouble *out_elems = (jdouble*)malloc(n * sizeof(jdouble));
    if (!out_elems) {
        (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT);
        (*env)->ReleasePrimitiveArrayCritical(env, jkernel, kernel, JNI_ABORT);
        throw_runtime(env, "malloc failed");
        return NULL;
    }
    int rc = sig_conv1d((const double*)input, (size_t)n, (const double*)kernel, (size_t)k, (double*)out_elems);
    (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT);
    (*env)->ReleasePrimitiveArrayCritical(env, jkernel, kernel, JNI_ABORT);
    if (rc != SIG_SUCCESS) {
        free(out_elems);
        throw_runtime(env, "conv1d failed");
        return NULL;
    }
    (*env)->SetDoubleArrayRegion(env, out, 0, n, out_elems);
    free(out_elems);
    return out;
}

/* movingAverage -> double[] */
JNIEXPORT jdoubleArray JNICALL Java_jni_SigJNI_movingAverage(JNIEnv *env, jclass cls, jdoubleArray jinput, jint window) {
    if (jinput == NULL) { throw_runtime(env, "null input"); return NULL; }
    jsize n = (*env)->GetArrayLength(env, jinput);
    jdouble *input = (*env)->GetPrimitiveArrayCritical(env, jinput, NULL);
    if (input == NULL) { throw_runtime(env, "GetPrimitiveArrayCritical failed"); return NULL; }
    jdoubleArray out = (*env)->NewDoubleArray(env, n);
    if (out == NULL) { (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT); throw_runtime(env, "NewDoubleArray failed"); return NULL; }
    jdouble *out_elems = (jdouble*)malloc(n * sizeof(jdouble));
    if (!out_elems) { (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT); throw_runtime(env, "malloc failed"); return NULL; }
    int rc = sig_moving_average((const double*)input, (size_t)n, (size_t)window, (double*)out_elems);
    (*env)->ReleasePrimitiveArrayCritical(env, jinput, input, JNI_ABORT);
    if (rc != SIG_SUCCESS) { free(out_elems); throw_runtime(env, "moving_average failed"); return NULL; }
    (*env)->SetDoubleArrayRegion(env, out, 0, n, out_elems);
    free(out_elems);
    return out;
}

/* distance2d, angle2d, dot */
JNIEXPORT jdouble JNICALL Java_jni_SigJNI_distance2d(JNIEnv *env, jclass cls, jdouble x1, jdouble y1, jdouble x2, jdouble y2) {
    return (jdouble)sig_distance_2d((double)x1, (double)y1, (double)x2, (double)y2);
}

JNIEXPORT jdouble JNICALL Java_jni_SigJNI_angle2d(JNIEnv *env, jclass cls, jdouble x1, jdouble y1, jdouble x2, jdouble y2) {
    return (jdouble)sig_angle_2d((double)x1, (double)y1, (double)x2, (double)y2);
}

JNIEXPORT jdouble JNICALL Java_jni_SigJNI_dot(JNIEnv *env, jclass cls, jdoubleArray ja, jdoubleArray jb) {
    if (ja == NULL || jb == NULL) { throw_runtime(env, "null array"); return 0.0; }
    jsize n = (*env)->GetArrayLength(env, ja);
    if (n != (*env)->GetArrayLength(env, jb)) { throw_runtime(env, "array length mismatch"); return 0.0; }
    jdouble *a = (*env)->GetPrimitiveArrayCritical(env, ja, NULL);
    jdouble *b = (*env)->GetPrimitiveArrayCritical(env, jb, NULL);
    if (a == NULL || b == NULL) { if (a) (*env)->ReleasePrimitiveArrayCritical(env, ja, a, JNI_ABORT); if (b) (*env)->ReleasePrimitiveArrayCritical(env, jb, b, JNI_ABORT); throw_runtime(env, "GetPrimitiveArrayCritical failed"); return 0.0; }
    double res = sig_dot((const double*)a, (const double*)b, (size_t)n);
    (*env)->ReleasePrimitiveArrayCritical(env, ja, a, JNI_ABORT);
    (*env)->ReleasePrimitiveArrayCritical(env, jb, b, JNI_ABORT);
    return (jdouble)res;
}