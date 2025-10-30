#!/usr/bin/env bash
# run_pi_all.sh - collect timing for pi programs

# --- USER CONFIGURATION START ---
# NOTE: NUM_ITERATIONS and T_SEQ MUST be set in the shell BEFORE running this script.
if [ -z "$NUM_ITERATIONS" ] || [ -z "$T_SEQ" ]; then
    echo "ERROR: Please run 'export NUM_ITERATIONS=YOUR_ITER_COUNT' and 'export T_SEQ=YOUR_SERIAL_TIME' first."
    exit 1
fi
# --- USER CONFIGURATION END ---

SERIAL=./pi-serial
PTHREADS=./pthreads_pi
OPENMP=./omp_pi
OUTPUT_FILE="pi_results.csv"
THREADS="1 2 4 8 16"

# Function to extract the time (the last column of the "Execution Time (s):" line)
get_time() {
    # Execute the command and extract the time value
    eval "$@" 2>&1 | grep "Execution Time (s):" | awk '{print $NF}'
}

echo "threads,model,time_sec,speedup,efficiency" > $OUTPUT_FILE

# 1. SERIAL BASELINE (T=1)
echo "Running serial baseline..."
SERIAL_TIME_ACTUAL=$(get_time "$SERIAL $NUM_ITERATIONS")
echo "1,serial,${SERIAL_TIME_ACTUAL},1.0,1.0" >> $OUTPUT_FILE
echo "--- Using T_SEQ=${T_SEQ} for calculations ---"


# 2. PTHREADS RUNS
for t in $THREADS; do
    echo "Running pthreads with $t threads..."
    T_PAR=$(get_time "$PTHREADS $NUM_ITERATIONS $t")
    if [ -z "$T_PAR" ]; then T_PAR=0; fi
    SPEEDUP=$(echo "$T_SEQ / $T_PAR" | bc -l 2>/dev/null)
    if [ -z "$SPEEDUP" ]; then SPEEDUP=0.0; fi
    EFFICIENCY=$(echo "$SPEEDUP / $t" | bc -l 2>/dev/null)
    if [ -z "$EFFICIENCY" ]; then EFFICIENCY=0.0; fi
    printf "%d,pthreads,%.6f,%.4f,%.4f\n" $t "$T_PAR" "$SPEEDUP" "$EFFICIENCY" >> $OUTPUT_FILE
done

# 3. OPENMP RUNS
for t in $THREADS; do
    echo "Running OpenMP with $t threads..."
    T_PAR=$(get_time "$OPENMP $NUM_ITERATIONS $t")
    if [ -z "$T_PAR" ]; then T_PAR=0; fi
    SPEEDUP=$(echo "$T_SEQ / $T_PAR" | bc -l 2>/dev/null)
    if [ -z "$SPEEDUP" ]; then SPEEDUP=0.0; fi
    EFFICIENCY=$(echo "$SPEEDUP / $t" | bc -l 2>/dev/null)
    if [ -z "$EFFICIENCY" ]; then EFFICIENCY=0.0; fi
    printf "%d,openmp,%.6f,%.4f,%.4f\n" $t "$T_PAR" "$SPEEDUP" "$EFFICIENCY" >> $OUTPUT_FILE
done

echo "✅ Results saved to ${OUTPUT_FILE}"
