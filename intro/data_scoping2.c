#include <stdio.h>
#include <omp.h>

int main() {
    int a = 0;
    int b = 10;
    int c = 20;

    // The compiler will throw an error if you forget to scope 'a', 'b', or 'c'
    #pragma omp parallel default(none) shared(a) firstprivate(b) private(c) num_threads(2)
    {
        int tid = omp_get_thread_num();
        c = tid * 5;
        #pragma omp critical
        {
            a += (b + c);
        }
        
        
        printf("Thread %d: a=%d, b=%d, c=%d\n", tid, a, b, c);
    }

    return 0;
}