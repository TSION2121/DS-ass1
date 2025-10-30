import pandas as pd
import matplotlib.pyplot as plt

# 1. Read the CSV
df = pd.read_csv('stream_results.csv')

# 2. Check if it's empty
if df.empty or len(df) == 0:
    print("❌ ERROR: stream_results.csv has no data rows.")
    print("Run your run_stream_all.sh again to collect results.")
    exit(1)

# 3. Clean and pivot
df['kernel'] = df['kernel'].str.strip()
pivot = df.pivot_table(index='threads', columns='kernel',
                       values='bandwidth_MBps', aggfunc='mean').sort_index()
pivot.to_csv('stream_bandwidth_pivot.csv')

# 4. Plot
ax = pivot.plot(marker='o')
ax.set_xlabel('Number of OpenMP threads')
ax.set_ylabel('Bandwidth (MB/s)')
ax.set_title('STREAM: Bandwidth vs OpenMP Threads')
ax.grid(True)
ax.set_xticks(pivot.index.tolist())
plt.tight_layout()
plt.savefig('stream_bandwidth_vs_threads.png')
print('✅ Saved stream_bandwidth_vs_threads.png and stream_bandwidth_pivot.csv')
plt.show()
