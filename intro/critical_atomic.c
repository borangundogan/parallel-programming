#include <stdio.h>
#include <omp.h>

#define ITERATIONS 100000000 // 100 Million operations

int main() {
    long long a = 0;
    double start_time, end_time;

    printf("Starting tests with %d threads...\n\n", omp_get_max_threads());

    // --- CASE 0: NO SYNC (RACE CONDITION) ---
    // FASTEST but INCORRECT. Threads overwrite each other.
    a = 0;
    start_time = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for
        for(int i=0; i < ITERATIONS; i++) {
            a++; // No protection!
        }
    }
    end_time = omp_get_wtime();
    printf("RACE CONDITION Time: %f sec | Result: %lld (WRONG! Expected %d)\n", 
            end_time - start_time, a, ITERATIONS);

    // --- CASE 1: CRITICAL ---
    // SLOWEST but CORRECT. Software lock on every iteration.
    a = 0;
    start_time = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for
        for(int i=0; i < ITERATIONS; i++) {
            #pragma omp critical
            a++; 
        }
    }
    end_time = omp_get_wtime();
    printf("CRITICAL       Time: %f sec | Result: %lld\n", end_time - start_time, a);

    // --- CASE 2: ATOMIC ---
    // FAST but CORRECT. Uses hardware-level instructions.
    a = 0;
    start_time = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp for
        for(int i=0; i < ITERATIONS; i++) {
            #pragma omp atomic
            a++;
        }
    }
    end_time = omp_get_wtime();
    printf("ATOMIC         Time: %f sec | Result: %lld\n", end_time - start_time, a);

    // --- CASE 3: REDUCTION ---
    // BEST PRACTICE. Local copies for each thread, merged at the end.
    a = 0;
    start_time = omp_get_wtime();
    #pragma omp parallel for reduction(+:a)
    for(int i=0; i < ITERATIONS; i++) {
        a++;
    }
    end_time = omp_get_wtime();
    printf("REDUCTION      Time: %f sec | Result: %lld\n", end_time - start_time, a);

    return 0;
}