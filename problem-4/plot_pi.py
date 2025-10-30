import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Load the data from the CSV file
try:
    df = pd.read_csv('pi_results.csv')
except FileNotFoundError:
    print("Error: pi_results.csv not found. Please ensure the data collection script ran successfully.")
    exit()

# Filter out the serial baseline, as it skews the parallel plots
df_parallel = df[df['model'] != 'serial'].copy()

# Ensure thread column is numeric for plotting
df_parallel['threads'] = pd.to_numeric(df_parallel['threads'])

# -----------------------------------------------------------
# 1. Speedup Plot (Required for 1.a and 2.a)
# -----------------------------------------------------------
plt.figure(figsize=(10, 6))

# Plot Pthreads Speedup
df_pthreads = df_parallel[df_parallel['model'] == 'pthreads']
plt.plot(df_pthreads['threads'], df_pthreads['speedup'], marker='o', label='Pthreads Speedup')

# Plot OpenMP Speedup
df_openmp = df_parallel[df_parallel['model'] == 'openmp']
plt.plot(df_openmp['threads'], df_openmp['speedup'], marker='s', label='OpenMP Speedup')

# Plot Ideal Speedup (y=x)
ideal_threads = np.array([1, 2, 4, 8, 16])
plt.plot(ideal_threads, ideal_threads, linestyle='--', color='gray', label='Ideal Speedup (y=p)')

plt.title('Parallel Speedup vs. Number of Threads (Fixed Workload)')
plt.xlabel('Number of Threads (p)')
plt.ylabel('Speedup (S_p = T_seq / T_par)')
plt.xticks(ideal_threads)
plt.grid(True, linestyle=':', alpha=0.7)
plt.legend()
plt.savefig('speedup_plot.png')
print("✅ Generated speedup_plot.png")
plt.close()


# -----------------------------------------------------------
# 2. Efficiency Plot (Required for 1.b and 2.b)
# -----------------------------------------------------------
plt.figure(figsize=(10, 6))

# Plot Pthreads Efficiency
plt.plot(df_pthreads['threads'], df_pthreads['efficiency'], marker='o', label='Pthreads Efficiency')

# Plot OpenMP Efficiency
plt.plot(df_openmp['threads'], df_openmp['efficiency'], marker='s', label='OpenMP Efficiency')

# Plot Ideal Efficiency (y=1)
plt.axhline(y=1.0, color='gray', linestyle='--', label='Ideal Efficiency (y=1)')

plt.title('Parallel Efficiency vs. Number of Threads (Fixed Workload)')
plt.xlabel('Number of Threads (p)')
plt.ylabel('Efficiency (E_p = S_p / p)')
plt.xticks(ideal_threads)
plt.yticks(np.arange(0, 1.1, 0.1))
plt.grid(True, linestyle=':', alpha=0.7)
plt.legend()
plt.savefig('efficiency_plot.png')
print("✅ Generated efficiency_plot.png")
plt.close()


# -----------------------------------------------------------
# 3. Amdahl's Law Discussion Point (No plot required, but useful for analysis)
# -----------------------------------------------------------

# Use the best observed OpenMP performance to estimate the serial fraction (f)
# We will use the maximum speedup (S_max) to illustrate the theoretical limit
S_max_openmp = df_openmp['speedup'].max()

# Amdahl's Law (S(p) = 1 / [f + (1-f)/p]) gives the speedup limit as p approaches infinity
# S_inf = 1 / f
# Therefore, f = 1 / S_inf.
# Assuming your physical core count is the realistic maximum for this workload (let p=4 or 8)

# Estimate f based on the plateau speedup (around p=8, S=0.9787)
S_plateau = df_openmp[df_openmp['threads'] == 8]['speedup'].iloc[0]
p_plateau = 8

# Rearrange Amdahl's Law: f = (1/S_p - 1/p) / (1 - 1/p)
f_estimate = (1/S_plateau - 1/p_plateau) / (1 - 1/p_plateau)

print("\n--- Amdahl's Law Estimation (Discussion Point) ---")
print(f"Using OpenMP T={p_plateau} Speedup (S_p = {S_plateau:.4f}):")
print(f"Estimated Serial Fraction (f): {f_estimate:.4f}")
print(f"This means {f_estimate*100:.2f}% of the program is effectively non-parallelizable (overhead + serial work).")
print(f"The maximum theoretical speedup (S_inf = 1/f) is: {1/f_estimate:.2f}")

