#!/usr/bin/env bash
# run_stream_all.sh - updated parser for STREAM output table format

BINARY=./stream_omp
OUTCSV=stream_results.csv
THREADS=(1 2 4 8 16)

echo "threads,kernel,bandwidth_MBps,avg_time_sec,min_time_sec,max_time_sec" > $OUTCSV

for t in "${THREADS[@]}"; do
  echo "=== Running with OMP_NUM_THREADS=$t ==="
  export OMP_NUM_THREADS=$t
  RAWOUT=$($BINARY)

  # Save full raw output for reference
  echo "=== OMP_NUM_THREADS=$t ===" > stream_raw_t${t}.txt
  echo "$RAWOUT" >> stream_raw_t${t}.txt

  # Parse the table lines that start with Copy:, Scale:, Add:, Triad:
  echo "$RAWOUT" | grep -E "^(Copy|Scale|Add|Triad):" | while read -r line; do
    # Example line:
    # Copy:           32029.0     0.010575     0.009991     0.011228
    kernel=$(echo "$line" | awk '{print $1}' | tr -d ':')
    bw=$(echo "$line" | awk '{print $2}')
    avg=$(echo "$line" | awk '{print $3}')
    min=$(echo "$line" | awk '{print $4}')
    max=$(echo "$line" | awk '{print $5}')
    echo "$t,$kernel,$bw,$avg,$min,$max" >> $OUTCSV
  done

done

echo "✅ Done. Results saved to $OUTCSV and stream_raw_t*.txt"
