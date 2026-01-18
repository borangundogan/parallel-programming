#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 2000

int main() {
    double *A = (double *)malloc(N * N * sizeof(double));
    double *B = (double *)malloc(N * N * sizeof(double));
    double *C = (double *)malloc(N * N * sizeof(double));

    // Initialize matrices
    for (int i = 0; i < N * N; i++) {
        A[i] = 1.0;
        B[i] = 2.0;
        C[i] = 0.0;
    }

    printf("Starting comparison for N=%d with %d threads...\n\n", N, omp_get_max_threads());

    // --- CASE 1: STANDARD (i-j-k) ---
    // Problem: Inner loop 'k' accesses B[k*N + j] column-wise (Slow, Cache Misses)
    double start1 = omp_get_wtime();
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            double sum = 0.0;
            for (int k = 0; k < N; k++) {
                sum += A[i * N + k] * B[k * N + j];
            }
            C[i * N + j] = sum;
        }
    }
    double end1 = omp_get_wtime();
    printf("1. Standard (i-j-k) Time:  %f seconds\n", end1 - start1);
    printf("   Sample Result: C[0] = %.1f\n\n", C[0]);

    // Reset Result Matrix
    for (int i = 0; i < N * N; i++) C[i] = 0.0;

    // --- CASE 2: OPTIMIZED (i-k-j) ---
    // Benefit: Inner loop 'j' accesses B and C row-wise (Fast, Cache Locality)
    double start2 = omp_get_wtime();
    #pragma omp parallel for
    for (int i = 0; i < N; i++) {
        for (int k = 0; k < N; k++) {
            double temp = A[i * N + k];
            for (int j = 0; j < N; j++) {
                C[i * N + j] += temp * B[k * N + j];
            }
        }
    }
    double end2 = omp_get_wtime();
    printf("2. Optimized (i-k-j) Time: %f seconds\n", end2 - start2);
    printf("   Sample Result: C[0] = %.1f\n\n", C[0]);

    // Cleanup
    free(A); free(B); free(C);
    return 0;
}