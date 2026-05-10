#!/usr/bin/env bash
# Round-2 promote/replicate/capacity/mitigation/eps31 driver bundle.
#
# Usage:
#   ./experimental/results/round2_run_bundle.sh promote     # ~2-3h on 16 threads
#   ./experimental/results/round2_run_bundle.sh capacity    # ~3h on 16 threads
#   ./experimental/results/round2_run_bundle.sh mitigation  # ~2h on 16 threads
#   ./experimental/results/round2_run_bundle.sh eps31       # ~1h on 16 threads
#   ./experimental/results/round2_run_bundle.sh all         # sequential
#
# Sharded usage (when threading is unstable on this host):
#   N=4
#   for i in $(seq 0 $((N-1))); do
#     META_PBS_PARALLEL_MODE=shards \
#     META_PBS_SHARD_TOTAL=$N META_PBS_SHARD_INDEX=$i \
#     META_PBS_TRUE_UINT64_PROMOTE_REPLICATE=1 \
#     META_PBS_TRUE_UINT64_STAR=1 \
#     META_PBS_TRUE_UINT64_PROMOTE=1 \
#     META_PBS_TRUE_UINT64_REPEAT_KEYS=20 \
#     META_PBS_PROMOTE_REPLICATES=3 \
#     ./thirdparty/TFHEpp/build/test/meta_pbs_truncrepeat \
#       > experimental/results/shard_promote_$i.log 2>&1 &
#   done
#   wait
#   ./experimental/results/round2_merge_shards.py \
#     experimental/results/meta_pbs_truncrepeat_star_summary.jsonl \
#     experimental/results/shard_promote_*.log
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

THREADS="${META_PBS_THREADS:-$(nproc)}"
BIN=./thirdparty/TFHEpp/build/test/meta_pbs_truncrepeat
[[ -x "$BIN" ]] || { echo "missing $BIN; build first"; exit 1; }

mkdir -p experimental/results
LOG_DIR=experimental/results/round2_logs
mkdir -p "$LOG_DIR"

run_promote() {
  echo "==> promote replicate (threads=$THREADS, replicates=3, repeat_keys=20)"
  unset META_PBS_FAST META_PBS_TRUE_UINT64_INPUT_CAPACITY \
        META_PBS_TRUE_UINT64_ALPHA_MITIGATION \
        META_PBS_TRUE_UINT64_INPUT_CAPACITY_FULL \
        META_PBS_TRUE_UINT64_EPS31_FULL_ABLATION
  META_PBS_THREADS="$THREADS" \
  META_PBS_PARALLEL_MODE=threads \
  META_PBS_TRUE_UINT64_STAR=1 \
  META_PBS_TRUE_UINT64_PROMOTE=1 \
  META_PBS_TRUE_UINT64_REPEAT_KEYS=20 \
  META_PBS_PROMOTE_REPLICATES=3 \
  META_PBS_TRUE_UINT64_PROMOTE_REPLICATE=1 \
  META_PBS_TRUE_UINT64_FAIL_REPLAY=1 \
  "$BIN" 2>&1 | tee "$LOG_DIR/promote_replicate.log"
}

run_capacity() {
  echo "==> input capacity full (threads=$THREADS, repeats=20)"
  unset META_PBS_FAST META_PBS_TRUE_UINT64_INPUT_CAPACITY_SMALL \
        META_PBS_TRUE_UINT64_ALPHA_MITIGATION \
        META_PBS_TRUE_UINT64_PROMOTE_REPLICATE \
        META_PBS_TRUE_UINT64_EPS31_FULL_ABLATION
  META_PBS_THREADS="$THREADS" \
  META_PBS_PARALLEL_MODE=threads \
  META_PBS_TRUE_UINT64_STAR=1 \
  META_PBS_TRUE_UINT64_INPUT_CAPACITY_FULL=1 \
  META_PBS_TRUE_UINT64_INPUT_CAPACITY_REPEATS=20 \
  "$BIN" 2>&1 | tee "$LOG_DIR/input_capacity_full.log"
}

run_mitigation() {
  echo "==> alpha mitigation (threads=$THREADS, replicates=3, repeat_keys=20)"
  unset META_PBS_FAST
  META_PBS_THREADS="$THREADS" \
  META_PBS_PARALLEL_MODE=threads \
  META_PBS_TRUE_UINT64_STAR=1 \
  META_PBS_TRUE_UINT64_ALPHA_MITIGATION=1 \
  META_PBS_TRUE_UINT64_REPEAT_KEYS=20 \
  META_PBS_PROMOTE_REPLICATES=3 \
  "$BIN" 2>&1 | tee "$LOG_DIR/alpha_mitigation.log"
}

run_eps31() {
  echo "==> eps31 full ablation (threads=$THREADS, replicates=2, repeat_keys=20)"
  unset META_PBS_FAST
  META_PBS_THREADS="$THREADS" \
  META_PBS_PARALLEL_MODE=threads \
  META_PBS_TRUE_UINT64_STAR=1 \
  META_PBS_TRUE_UINT64_EPS31_FULL_ABLATION=1 \
  META_PBS_TRUE_UINT64_REPEAT_KEYS=20 \
  META_PBS_EPS31_REPLICATES=2 \
  META_PBS_EPS31_QEXACT_SMOKE_REPEATS=5 \
  "$BIN" 2>&1 | tee "$LOG_DIR/eps31_full_ablation.log"
}

case "${1:-help}" in
  promote)    run_promote ;;
  capacity)   run_capacity ;;
  mitigation) run_mitigation ;;
  eps31)      run_eps31 ;;
  all)        run_promote; run_capacity; run_mitigation; run_eps31 ;;
  *) echo "usage: $0 {promote|capacity|mitigation|eps31|all}"; exit 1 ;;
esac
