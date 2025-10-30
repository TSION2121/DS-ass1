#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

volatile double pi_global_sum = 0.0;
pthread_mutex_t mutex_sum;

typedef struct {
    long long start_iter;
    long long end_iter;
} thread_data_t;

double time_diff(struct timeval *start, struct timeval *end) {
    return (end->tv_sec - start->tv_sec) + 1e-6 * (end->tv_usec - start->tv_usec);
}

void *calculate_pi_thread(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    double pi_local_sum = 0.0;
    long long i;

    for (i = data->start_iter; i < data->end_iter; i++) {
        double term = 1.0 / (2.0 * i + 1.0);
        if (i % 2 != 0) {
            pi_local_sum -= term;
        } else {
            pi_local_sum += term;
        }
    }

    // Combine local sum using a mutex
    pthread_mutex_lock(&mutex_sum);
    pi_global_sum += pi_local_sum;
    pthread_mutex_unlock(&mutex_sum);

    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <number_of_iterations> <number_of_threads>\n", argv[0]);
        return 1;
    }

    long long num_iterations = atoll(argv[1]);
    int num_threads = atoi(argv[2]);

    long long iterations_per_thread = num_iterations / num_threads;
    long long remaining_iterations = num_iterations % num_threads;

    pthread_t threads[num_threads];
    thread_data_t thread_data[num_threads];

    pthread_mutex_init(&mutex_sum, NULL);
    pi_global_sum = 0.0;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    long long current_start = 0;
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].start_iter = current_start;
        thread_data[i].end_iter = current_start + iterations_per_thread + (i < remaining_iterations ? 1 : 0);
        current_start = thread_data[i].end_iter;

        if (pthread_create(&threads[i], NULL, calculate_pi_thread, &thread_data[i]) != 0) {
            perror("Error creating thread");
            return 1;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    double pi = 4.0 * pi_global_sum;

    gettimeofday(&end, NULL);
    double elapsed_time = time_diff(&start, &end);

    pthread_mutex_destroy(&mutex_sum);

    // IMPORTANT: Keep this exact output format for the script to work!
    printf("Pthreads: T=%d, PI = %.15f, Time = %.6f s\n", num_threads, pi, elapsed_time);
    printf("Execution Time (s): %.6f\n", elapsed_time);
    return 0;
}
