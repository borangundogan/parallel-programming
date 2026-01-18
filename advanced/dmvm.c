#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 10000 // Columns
#define M 10000 // Rows

void reset_vector(double *v, int size) {
    for (int i = 0; i < size; i++) v[i] = 0.0;
}

int main() {
    double *mat = (double *)malloc(N * M * sizeof(double));
    double *rhs = (double *)malloc(N * sizeof(double));
    double *lhs = (double *)malloc(M * sizeof(double));export OMP_PROC_BIND=close

    // Initialize data
    for (int i = 0; i < N * M; i++) mat[i] = 1.0;
    for (int i = 0; i < N; i++) rhs[i] = 2.0;

    printf("Matrix Size: %d x %d | Threads: %d\n", M, N, omp_get_max_threads());
    printf("----------------------------------------------------------\n");

    // --- CASE 1: SERIAL ---
    reset_vector(lhs, M);
    double start = omp_get_wtime();
    for (int c = 0; c < N; c++) {
        int offset = M * c;
        for (int r = 0; r < M; r++) {
            lhs[r] += mat[r + offset] * rhs[c];
        }
    }
    printf("1. Serial Time:          %f seconds\n", omp_get_wtime() - start);

    // --- CASE 2: POOR PARALLELIZATION (Inner loop only) ---
    // Problem: Frequent parallel region entry/exit + Implicit Barriers
    reset_vector(lhs, M);
    start = omp_get_wtime();
    for (int c = 0; c < N; c++) {
        int offset = M * c;
        #pragma omp parallel for
        for (int r = 0; r < M; r++) {
            lhs[r] += mat[r + offset] * rhs[c];
        }
    }
    printf("2. Poor Parallel Time:   %f seconds (High Overhead)\n", omp_get_wtime() - start);

    // --- CASE 3: OPTIMIZED (Static + Nowait) ---
    // Benefit: One parallel region + No barriers between columns
    reset_vector(lhs, M);
    start = omp_get_wtime();
    #pragma omp parallel
    {
        for (int c = 0; c < N; c++) {
            int offset = M * c;
            #pragma omp for schedule(static) nowait
            for (int r = 0; r < M; r++) {
                lhs[r] += mat[r + offset] * rhs[c];
            }
        }
    }
    printf("3. Optimized Time:       %f seconds (Static + Nowait)\n", omp_get_wtime() - start);

    free(mat); free(rhs); free(lhs);
    return 0;
}