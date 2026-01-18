#include <stdio.h>
#include <omp.h>
#include <unistd.h>

double start_time;

void print_msg(int tid, char* event) {
    printf("[Time: %.3f s] [Thread %d] %s\n", omp_get_wtime() - start_time, tid, event);
}

int main() {
    int tid;
    
    // --- SCENARIO 1: DEFAULT (Implicit Barrier) ---
    printf("\n--- SCENARIO 1: Default (Threads MUST wait at loop end) ---\n");
    start_time = omp_get_wtime();
    #pragma omp parallel private(tid) num_threads(4)
    {
        tid = omp_get_thread_num();
        #pragma omp for // Standard: Has an implicit barrier at the end
        for(int i = 0; i < 4; i++) {
            if(tid == 0) usleep(500000); // Thread 0 lags by 0.5s
            print_msg(tid, "Finished loop iteration");
        }
        // You will see Threads 1, 2, 3 wait for 0.5s here because of the implicit barrier
        print_msg(tid, "Doing extra work after loop");
    }

    // --- SCENARIO 2: NOWAIT + MANUAL BARRIER ---
    printf("\n--- SCENARIO 2: Nowait (Threads skip loop wait, stop at Barrier) ---\n");
    start_time = omp_get_wtime();
    #pragma omp parallel private(tid) num_threads(4)
    {
        tid = omp_get_thread_num();
        #pragma omp for nowait // Nowait: Removes the implicit barrier
        for(int i = 0; i < 4; i++) {
            if(tid == 0) usleep(500000); // Thread 0 lags by 0.5s
            print_msg(tid, "Finished loop iteration");
        }
        // Threads 1, 2, 3 will start this at ~0.000s without waiting!
        print_msg(tid, "Doing extra work IMMEDIATELY");

        #pragma omp barrier // Manual Stop: Everyone must wait here now
        if(tid == 0) print_msg(tid, "RESULT: Everyone finally caught up at the barrier");
    }

    // --- SCENARIO 3: NOWAIT + NO BARRIER ---
    printf("\n--- SCENARIO 3: Chaos (No synchronization at all) ---\n");
    start_time = omp_get_wtime();
    #pragma omp parallel private(tid) num_threads(4)
    {
        tid = omp_get_thread_num();
        #pragma omp for nowait
        for(int i = 0; i < 4; i++) {
            if(tid == 0) usleep(500000); 
            print_msg(tid, "Finished loop iteration");
        }
        print_msg(tid, "Doing extra work and exiting parallel block...");
        
        // Without a barrier, Thread 1, 2, 3 will be "done" with the parallel region 
        // while Thread 0 is still sleeping in its loop!
    }

    return 0;
}