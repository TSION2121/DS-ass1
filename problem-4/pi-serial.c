#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>

// Function to calculate the difference between two timeval structs in seconds
double time_diff(struct timeval *start, struct timeval *end) {
    return (end->tv_sec - start->tv_sec) + 1e-6 * (end->tv_usec - start->tv_usec);
}

// Function to calculate Pi using the Leibniz series (sequential)
void calculate_pi_serial(long long num_iterations) {
    double pi_sum = 0.0;
    long long i;

    // Start timing
    struct timeval start, end;
    gettimeofday(&start, NULL);

    // Main calculation loop
    for (i = 0; i < num_iterations; i++) {
        // The term is (-1)^k / (2k + 1).
        double term = 1.0 / (2.0 * i + 1.0);
        if (i % 2 != 0) {
            pi_sum -= term;
        } else {
            pi_sum += term;
        }
    }

    // Multiply the sum by 4
    double pi = 4.0 * pi_sum;

    // End timing
    gettimeofday(&end, NULL);
    double elapsed_time = time_diff(&start, &end);

    // IMPORTANT: Keep this exact output format for the script to work!
    printf("Serial: PI = %.15f, Time = %.6f s\n", pi, elapsed_time);
    printf("Execution Time (s): %.6f\n", elapsed_time);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_iterations>\n", argv[0]);
        return 1;
    }

    long long num_iterations = atoll(argv[1]);
    if (num_iterations <= 0) {
        fprintf(stderr, "Number of iterations must be a positive integer.\n");
        return 1;
    }

    calculate_pi_serial(num_iterations);
    return 0;
}
