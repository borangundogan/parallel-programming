#include <stdio.h>
#include <omp.h>

int main() {
    int shared_var = 10;
    int private_var = 20;
    int firstprivate_var = 30;

    printf("Before Parallel Region:\n");
    printf("shared: %d, private: %d, firstprivate: %d\n\n", 
            shared_var, private_var, firstprivate_var);

    #pragma omp parallel private(private_var) firstprivate(firstprivate_var) shared(shared_var) num_threads(4)
    {
        int tid = omp_get_thread_num();

        // shared_var: All threads access the same instance 
        // private_var: Each thread gets an uninitialized local copy [cite: 166, 327]
        // firstprivate_var: Each thread gets a copy initialized with the original value [cite: 350]

        shared_var += tid; // Caution: Potential race condition in real apps [cite: 290]
        private_var = tid + 100;
        firstprivate_var += tid;

        printf("Thread %d -> shared: %d, private: %d, firstprivate: %d\n", 
                tid, shared_var, private_var, firstprivate_var);
    }

    printf("\nAfter Parallel Region:\n");
    // Shared value persists the changes made inside 
    // Original values of private/firstprivate variables are recovered [cite: 335, 375]
    printf("shared: %d, private: %d, firstprivate: %d\n", 
            shared_var, private_var, firstprivate_var);

    return 0;
}