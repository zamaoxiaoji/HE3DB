# Meta-PBS Plain TruncRepeat Reproduction Report

## Repository Fingerprint

```text
git rev-parse HEAD:
2b27696a2f39f1f7b47983f7ebe7ab7702602308
git status --short:
 M experimental/results/meta_pbs_plain_truncrepeat_report.md
 M experimental/results/meta_pbs_plain_truncrepeat_summary.jsonl
 M experimental/results/meta_pbs_truncrepeat_star_report.md
 M experimental/results/meta_pbs_truncrepeat_star_summary.jsonl
 M thirdparty/TFHEpp/test/meta_pbs_truncrepeat.cpp
?? .claude/
?? experimental/results/round2_logs/
?? experimental/results/trstar_freeze_jsonl_validation.txt
BRModSwitch grep:
thirdparty/TFHEpp/include/metapbs_truncrepeat.hpp:239:// BRModSwitch. It directly consumes integer quotient vectors from HomDivRem.
```

## Implementation Summary

- Algorithm 1 Meta-PBS path only.
- Plain TruncRepeat only; TruncRepeat* is not implemented.
- BRModSwitch is not used.
- HomDivRem uses raw quotient/remainder splitting with centered remainders; HomDivRemRaw128 covers 2^64 arithmetic.
- BlindRotateQuotient consumes quotient vectors directly and is cross-checked against vendored BlindRotate.

## Correctness Summary

- Required/blocking status: PASS
- Plaintext MetaPBS oracle covers all selected descriptors for identity and random LUTs.
- K2 plaintext t512/t1024/t2048 validates the offset and redundancy logic up to t2048.

## Selected Cases

| t | case | K | r | beta | T | delta | status | max_err | half_gap | reason |
|---|---|---|---|---|---|---|---|---:|---:|---|
|64|search_t64_rank0|1|{32,64}|{2}|{32}|{16,16}|PASS_SAFE|0.00540271|0.00781250|encrypted_pass_safe|
|128|search_t128_rank0|1|{16,64}|{4}|{24}|{16,16}|PASS_BUT_MARGIN_SMALL|0.00376366|0.00390625|encrypted_pass_small_margin|
|256|search_t256_rank0|1|{8,64}|{8}|{20}|{16,16}|FAIL_NOISE_MARGIN|0.00335545|0.00195312|lowest_observed_noise_margin_failure|
|512|search_t512_rank0|1|{4,64}|{16}|{18}|{16,16}|PLAINTEXT_ONLY|0.00000000|0.00097656|plaintext_selected_high_precision_noise_limited|
|1024|search_t1024_rank0|2|{2,16,128}|{8,8}|{25,40}|{24,32,48}|PLAINTEXT_ONLY|0.00000000|0.00048828|plaintext_selected_high_precision_noise_limited|
|2048|search_t2048_rank0|2|{1,16,128}|{16,8}|{24,40}|{24,32,48}|PLAINTEXT_ONLY|0.00000000|0.00024414|plaintext_selected_high_precision_noise_limited|

## Stability Classification

| t | selected case | classification | max_err | half_gap | note |
|---|---|---|---:|---:|---|
|64|search_t64_rank0|STABLE_REQUIRED_PASS|0.00540271|0.00781250|selected t64 encrypted identity/random passed repeated-key evaluation|
|128|search_t128_rank0|MARGINAL_PASS|0.00376366|0.00390625|encrypted candidate passes but margin is below 25 percent of half gap|
|256|search_t256_rank0|NOISE_LIMITED|0.00335545|0.00195312|plaintext oracle passes but encrypted max error crosses half decode gap|
|512|search_t512_rank0|PLAINTEXT_ONLY|0.00000000|0.00097656|plaintext oracle passes; encrypted diagnostics are not required under lvl01|
|1024|search_t1024_rank0|PLAINTEXT_ONLY|0.00000000|0.00048828|plaintext oracle passes; encrypted diagnostics are not required under lvl01|
|2048|search_t2048_rank0|PLAINTEXT_ONLY|0.00000000|0.00024414|plaintext oracle passes; encrypted diagnostics are not required under lvl01|

## Noise Summary

- Stage attribution, BR-only, and HTR-only rows are printed in the runtime log under `META_PBS_STAGE_TRACE_TABLE` and `META_PBS_NOISE_ATTRIBUTION_SUMMARY`.
- HTR noise rows are printed under `META_PBS_HTR_NOISE_TABLE` and written to JSONL.
- Under lvl01, t256 failures are consistent with max error above the half-decode gap 1/(2t).
- t128 is marginal across independent keys and is classified diagnostically instead of blocking.

## lvl02 And 64-bit Input Status

- lvl02 domain torus: uint32_t
- lvl02 target torus: uint64_t
- Finding: No stock compiled bkfftgen/EvalKey blind-rotate instantiation has uint64_t domain, but lvl22param (lvl2param -> lvl2param) is type-compatible with BlindRotateQuotient when using the test-local bkfftgen_alpha helper.
- Existing generic pieces: HomDivRemRaw128, encode/decode_torus_mod_t<uint64_t>, plaintext TV/oracle.
- True uint64 header path: PASS.
- True uint64 encrypted K0 smoke: not_run.
- Stock cloudkey/EvalKey still lacks a compiled uint64-domain blind-rotate entry; lvl22 is exercised through the test-local alpha BK helper.

## Low-noise Experiment Status

available_not_run: tlweSymEncrypt/trlweSymEncrypt/trgswSymEncrypt expose alpha; stock bkfftgen and TruncRepeatKeyGen hardcode alpha, test-local alpha generators are gated

## Conclusion

- Algorithm 1 semantics are reproduced for the tested plaintext descriptors.
- Plain TruncRepeat correctness is validated under the functional HTR threshold.
- Under lvl01 32-bit torus, encrypted precision is noise-limited around t128/t256.
- K2 plaintext up to t2048 validates offset/redundancy logic.
- Stable encrypted t256+ needs lower-noise TruncRepeat, TruncRepeat*, or true 64-bit input TLWE parameters.
