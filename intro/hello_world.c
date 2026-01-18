#include <stdio.h>
#include <omp.h> 

int main() {
    // Paralel 
    #pragma omp parallel
    {
        int id = omp_get_thread_num(); // Thread ID
        int n_threads = omp_get_num_threads(); // total thread number
        printf("Hello from thread %d of %d\n", id, n_threads);
    }
    return 0;
}