#include <stdio.h>
#include <math.h>

// Function to calculate T_serial = n^2
double T_serial(double n) {
    return n * n;
}

// Function to calculate T_parallel = n^2/p + log2(p)
double T_parallel(double n, double p) {
    // For p=1, log2(1) is 0. T_parallel = n^2.
    if (p < 1.0) return INFINITY; 
    return (n * n) / p + log2(p);
}

// Function to calculate Speedup and Efficiency
void calculate_metrics(double n, double p, double *Sp, double *Ep) {
    double T_seq = T_serial(n);
    double T_par = T_parallel(n, p);

    // Speedup (Sp) = T_serial / T_parallel
    *Sp = (T_par > 0) ? T_seq / T_par : 0.0;

    // Efficiency (Ep) = Speedup / p
    *Ep = (p > 0) ? *Sp / p : 0.0;
}

int main() {
    // Required values for n: 10, 20, 40, ..., 320
    double n_values[] = {10, 20, 40, 80, 160, 320};
    int n_count = sizeof(n_values) / sizeof(n_values[0]);

    // Required values for p: 1, 2, 4, ..., 128
    double p_values[] = {1, 2, 4, 8, 16, 32, 64, 128};
    int p_count = sizeof(p_values) / sizeof(p_values[0]);

    printf("--- Parallel Programming: Problem 1(a) Results ---\n");
    printf("T_serial = n^2 (us), T_parallel = n^2/p + log2(p) (us)\n");
    printf("------------------------------------------------------------------------------------------------------------------\n");
    printf("n\t| p\t| T_serial (us)\t| T_parallel (us)| Speedup (Sp)\t| Efficiency (Ep)\n");
    printf("------------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < n_count; i++) {
        double n = n_values[i];
        for (int j = 0; j < p_count; j++) {
            double p = p_values[j];
            double Sp, Ep;
            
            calculate_metrics(n, p, &Sp, &Ep);

            // Print with appropriate formatting
            printf("%.0f\t| %.0f\t| %.0f\t\t| %.4f\t| %.4f\t\t| %.4f\n", 
                   n, p, T_serial(n), T_parallel(n, p), Sp, Ep);
        }
        printf("------------------------------------------------------------------------------------------------------------------\n");
    }

    return 0;
}