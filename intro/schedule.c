#include <stdio.h>
#include <unistd.h>
#include <omp.h>

int main() {
    int n_iterations = 20;
    double start, end;

    // --- STATIC SCHEDULE ---
    printf("Using schedule(static, 2):\n");
    start = omp_get_wtime();
    #pragma omp parallel for schedule(static, 2) num_threads(4)
    for (int i = 0; i < n_iterations; i++) {
        if (i % 2 == 0) usleep(100000); // 100ms sleep for even iterations
    }
    end = omp_get_wtime();
    printf("Static Time: %f seconds\n\n", end - start);

    // --- DYNAMIC SCHEDULE ---
    printf("Using schedule(dynamic, 1):\n");
    start = omp_get_wtime();
    #pragma omp parallel for schedule(dynamic, 1) num_threads(4)
    for (int i = 0; i < n_iterations; i++) {
        if (i % 2 == 0) usleep(100000); 
    }
    end = omp_get_wtime();
    printf("Dynamic Time: %f seconds\n", end - start);

    return 0;
}