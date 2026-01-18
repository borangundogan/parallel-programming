#include <stdio.h>
#include <omp.h>

#define N 50000000 // Increased to 100 Million for meaningful timing

int main() {
    // Using static to avoid stack overflow for large N, or use malloc
    static double a[N], b[N], c[N]; 
    double total_sum = 0.0;
    double start_time, end_time;

    // 1. Initialize vectors (Sequential)
    for (int i = 0; i < N; i++) {
        b[i] = i * 1.0;
        c[i] = i * 2.0;
    }

    // Start Timer
    start_time = omp_get_wtime();

    // 2. Parallel loop with Reduction
    #pragma omp parallel for reduction(+:total_sum)
    for (int i = 0; i < N; i++) {
        a[i] = b[i] + c[i]; // Vector Addition: a = b + c
        total_sum += a[i];  // Scalar Summation
    }

    // End Timer
    end_time = omp_get_wtime();

    printf("Calculation finished in: %f seconds\n", end_time - start_time);
    printf("First element: a[0] = %.1f\n", a[0]);
    printf("Last element: a[%d] = %.1f\n", N-1, a[N-1]);
    printf("Total Sum: %.1f\n", total_sum);

    return 0;
}