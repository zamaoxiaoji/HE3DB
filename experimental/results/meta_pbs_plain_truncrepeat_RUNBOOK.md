# Meta-PBS Plain TruncRepeat — RUNBOOK

## What This Experiment Reproduces

- **Algorithm 1 Meta-PBS** from the Meta-PBS paper.
- **Plain TruncRepeat** only (not TruncRepeat*).
- **No BRModSwitch** — BlindRotateQuotient consumes integer quotient vectors directly.
- Target: **HE3DB vendored TFHEpp snapshot** (not upstream v10).

## How to Build and Run

### Fast required tests (≈2 min)
```bash
cd /path/to/HE3DB
cmake -S thirdparty/TFHEpp -B thirdparty/TFHEpp/build-release \
    -DENABLE_TEST=ON -DCMAKE_BUILD_TYPE=Release
cmake --build thirdparty/TFHEpp/build-release --target meta_pbs_truncrepeat -j$(nproc)
META_PBS_FAST=1 ./thirdparty/TFHEpp/build-release/test/meta_pbs_truncrepeat
```

### Full sweep (≈5 min)
```bash
./thirdparty/TFHEpp/build-release/test/meta_pbs_truncrepeat
```

### Repeat-key robustness
```bash
META_PBS_REPEAT_KEYS=5 ./thirdparty/TFHEpp/build-release/test/meta_pbs_truncrepeat
```

### lvl02 plaintext gate
```bash
cmake -S thirdparty/TFHEpp -B thirdparty/TFHEpp/build-lvl02 \
    -DENABLE_TEST=ON -DMETA_PBS_ENABLE_LVL02_EXPERIMENT=ON -DCMAKE_BUILD_TYPE=Release
cmake --build thirdparty/TFHEpp/build-lvl02 --target meta_pbs_truncrepeat -j$(nproc)
META_PBS_RUN_LVL02=1 META_PBS_FAST=1 ./thirdparty/TFHEpp/build-lvl02/test/meta_pbs_truncrepeat
```

### BRModSwitch guard
```bash
grep -R "BRModSwitch" -n thirdparty/TFHEpp/include thirdparty/TFHEpp/src thirdparty/TFHEpp/test || echo "CLEAN"
```

## How to Interpret Results

| Classification | Meaning |
|---|---|
| **PASS_SAFE** | Encrypted decoding correct, max_err < half_gap with margin |
| **PASS_BUT_MARGIN_SMALL** | Correct but max_err close to half_gap |
| **FAIL_NOISE_MARGIN** | Plaintext oracle passes but encrypted max_err > half_gap |
| **FAIL_IMPL_SUSPECT** | Plaintext oracle fails — implementation bug |
| **PLAINTEXT_ONLY** | Only plaintext oracle tested (no encrypted run) |

Exit code 0 means all **required/blocking** tests passed. Diagnostic noise-limited failures (t128/t256 encrypted) do NOT cause exit ≠ 0.

## Known Limitations

1. **lvl01 32-bit input torus** is noise-limited around t128/t256 under plain TruncRepeat.
2. **lvl02 target is uint64** but domain input remains uint32 — Algorithm 1 input Q stays 2^32.
3. **Plain TruncRepeat** has higher noise than TruncRepeat* (N=1024 external products vs locally-negacyclic column grouping).
4. **Encrypted t256+** needs lower noise or true 64-bit input TLWE.
5. Low-noise alpha override is limited: `bkfftgen`/`TruncRepeatKeyGen` hardcode alpha from param struct.

## Next Engineering Options

1. **Implement TruncRepeat\*** — reduces HomTruncRepeat noise via locally-negacyclic column grouping.
2. **Build true uint64 domain bootstrapping parameter** — requires `bkfftgen` and `BlindRotate` instantiation for a uint64-domain brP.
3. **Reduce TRK/BK noise** — wrap `trgswfftSymEncrypt` with custom alpha if API permits.
4. **Port to newer TFHEpp branch** — only if BRModSwitch can be bypassed or disabled.

## Files

| File | Purpose |
|---|---|
| `thirdparty/TFHEpp/include/metapbs_truncrepeat.hpp` | Header-only library |
| `thirdparty/TFHEpp/test/meta_pbs_truncrepeat.cpp` | Test driver |
| `thirdparty/TFHEpp/CMakeLists.txt` | Build hook (diff: +5 lines) |
| `experimental/results/meta_pbs_plain_truncrepeat_report.md` | Report |
| `experimental/results/meta_pbs_plain_truncrepeat_summary.jsonl` | Machine-readable results |
| `experimental/results/meta_pbs_truncrepeat_star_plan.md` | TruncRepeat* implementation plan |
| `experimental/results/meta_pbs_plain_truncrepeat_RUNBOOK.md` | This file |

## JSONL Validation

```bash
cd /path/to/HE3DB
grep -c '"kind"' experimental/results/meta_pbs_plain_truncrepeat_summary.jsonl
grep -oP '"kind"\s*:\s*"[^"]*"' experimental/results/meta_pbs_plain_truncrepeat_summary.jsonl | sort -u
```

Required kinds: `repo_fingerprint`, `implementation_summary`, `param_candidate`, `plaintext_result`, `encrypted_result`, `htr_noise_result`, `selected_case`, `stability_classification`, `torus_param_finding`, `low_noise_result`, `conclusion`.

## Baseline Status

**Plain TruncRepeat baseline is closed.** Next step: implement TruncRepeat* per `meta_pbs_truncrepeat_star_plan.md`.

