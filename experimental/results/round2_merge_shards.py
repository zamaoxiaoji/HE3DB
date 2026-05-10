#!/usr/bin/env python3
"""Merge shard JSONL outputs into a canonical round-2 summary.

Usage:
    round2_merge_shards.py <output_jsonl> <shard_log1> <shard_log2> ...

Each shard log is the stdout of one `meta_pbs_truncrepeat` invocation with
META_PBS_SHARD_TOTAL=N META_PBS_SHARD_INDEX=i. The script extracts JSONL
records (lines starting with `{`) from each shard, sorts by
(kind, candidate, lut, mask_mode, replicate_id|input_alpha_scale|fail_id|bk_alpha,
 repeat_keys, message_count) so the merged output is deterministic regardless
of shard ordering, then re-runs the strong invariant checks.
"""
import json
import sys
from pathlib import Path
from collections import Counter

KINDS = {
    "trstar_parallel_runtime",
    "trstar_true_uint64_promote_replicate",
    "trstar_true_uint64_promote_aggregate",
    "trstar_true_uint64_fail_replay",
    "trstar_true_uint64_input_capacity_full",
    "trstar_true_uint64_input_capacity_summary",
    "trstar_true_uint64_alpha_mitigation",
    "trstar_true_uint64_eps31_full_ablation",
    "trstar_final_sla",
    "trstar_selected_true_uint64_candidate",
}

def sort_key(rec):
    return (
        rec.get("kind", ""),
        rec.get("candidate", ""),
        rec.get("lut", ""),
        rec.get("mask_mode", ""),
        rec.get("replicate_id", -1),
        str(rec.get("input_alpha_scale", "")),
        rec.get("fail_id", ""),
        str(rec.get("bk_alpha", "")),
        str(rec.get("star_alpha", "")),
        rec.get("repeat_keys", 0),
        rec.get("message_count", 0),
    )

def main(argv):
    if len(argv) < 3:
        print(__doc__, file=sys.stderr)
        return 1
    out_path = Path(argv[1])
    shards = argv[2:]
    seen = set()
    rows = []
    counts = Counter()
    for s in shards:
        with open(s) as f:
            for line in f:
                line = line.strip()
                if not line.startswith("{"): continue
                try:
                    rec = json.loads(line)
                except Exception:
                    continue
                k = rec.get("kind", "")
                if k not in KINDS: continue
                key = json.dumps(rec, sort_keys=True)
                if key in seen: continue
                seen.add(key)
                rows.append(rec)
                counts[k] += 1
    rows.sort(key=sort_key)
    invariant_errors = []
    for r in rows:
        k = r.get("kind", "")
        if k == "trstar_true_uint64_promote_replicate":
            expected = r["repeat_keys"] * r["message_count"]
            if r["total"] != expected:
                invariant_errors.append(f"{k} total={r['total']} != {expected}")
            if r["pass_count"] > r["total"]:
                invariant_errors.append(f"{k} pass>total")
        elif k == "trstar_true_uint64_alpha_mitigation":
            expected = r["replicates"] * r["repeat_keys"] * r["message_count"]
            if r["total"] != expected:
                invariant_errors.append(f"{k} total={r['total']} != {expected}")
        elif k == "trstar_true_uint64_input_capacity_full":
            expected = r["repeat_keys"] * r["message_count"]
            if r["total"] != expected:
                invariant_errors.append(f"{k} total={r['total']} != {expected}")
    print(f"merged_rows={len(rows)} invariant_errors={len(invariant_errors)}")
    for k, v in sorted(counts.items()):
        print(f"  {k}: {v}")
    for e in invariant_errors[:20]:
        print(f"  ERR: {e}")
    if invariant_errors:
        return 2
    # Append (don't overwrite) the canonical jsonl so the existing report content survives.
    with open(out_path, "a") as f:
        for r in rows:
            f.write(json.dumps(r) + "\n")
    print(f"appended {len(rows)} rows to {out_path}")
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv))
