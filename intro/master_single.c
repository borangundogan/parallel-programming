#include <stdio.h>
#include <omp.h>
#include <unistd.h>

double start_time;

void log_msg(char* label) {
    printf("[Time: %.3f] Thread %d: %s\n", omp_get_wtime() - start_time, omp_get_thread_num(), label);
}

int main() {
    start_time = omp_get_wtime();

    #pragma omp parallel num_threads(4)
    {
        // --- MASTER TEST ---
        #pragma omp master
        {
            log_msg("MASTER starting (Thread 0 only)");
            sleep(1); // Master is busy for 1 second
            log_msg("MASTER finished");
        }
        // Threads 1, 2, 3 will NOT wait for master. 
        // They will print this message immediately (~0.000s).
        if (omp_get_thread_num() != 0) {
            log_msg("Skipped master and moving on immediately...");
        }

        #pragma omp barrier // Synchronize before the next test
        #pragma omp master 
        if(omp_get_thread_num() == 0) printf("\n--- Switching to SINGLE Test ---\n\n");
        #pragma omp barrier

        // --- SINGLE TEST ---
        #pragma omp single
        {
            log_msg("SINGLE task starting (one thread only)");
            sleep(1); // This thread is busy for 1 second
            log_msg("SINGLE task finished");
        }
        // Everyone (0, 1, 2, 3) will wait until the single task is done.
        // No one will print this message before 1.000s mark.
        log_msg("Proceeding after SINGLE (everyone waited)");
    }

    return 0;
}