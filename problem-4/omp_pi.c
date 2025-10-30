#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <sys/time.h>

double time_diff(struct timeval *start, struct timeval *end) {
    return (end->tv_sec - start->tv_sec) + 1e-6 * (end->tv_usec - start->tv_usec);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <number_of_iterations> <number_of_threads>\n", argv[0]);
        return 1;
    }

    long long num_iterations = atoll(argv[1]);
    int num_threads = atoi(argv[2]);

    if (num_iterations <= 0 || num_threads <= 0) {
        fprintf(stderr, "Iterations and threads must be positive integers.\n");
        return 1;
    }

    omp_set_num_threads(num_threads);

    double pi_sum = 0.0;
    long long i;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    // Parallel calculation using OpenMP reduction
    #pragma omp parallel for reduction(+:pi_sum)
    for (i = 0; i < num_iterations; i++) {
        double term = 1.0 / (2.0 * i + 1.0);
        if (i % 2 != 0) {
            pi_sum -= term;
        } else {
            pi_sum += term;
        }
    }

    double pi = 4.0 * pi_sum;

    gettimeofday(&end, NULL);
    double elapsed_time = time_diff(&start, &end);

    // IMPORTANT: Keep this exact output format for the script to work!
    printf("OpenMP: T=%d, PI = %.15f, Time = %.6f s\n", num_threads, pi, elapsed_time);
    printf("Execution Time (s): %.6f\n", elapsed_time);
    return 0;
}
