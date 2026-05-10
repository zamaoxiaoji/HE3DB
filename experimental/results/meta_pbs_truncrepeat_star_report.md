# Meta-PBS TruncRepeat\* Report

TruncRepeat\* in this implementation is locally-negacyclic grouping, not an automorphism-based packing implementation.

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
BRModSwitch grep classification: no_code_matches
```

## Formula Mapping

- TruncPad\* groups (epsilon+1) consecutive secret-key coefficients per block; each block uses one TRGSW key.
- TruncRepeat\* = TruncPad\* combined with R_beta = sum_{h in centered_range(beta)} X^h, baked into the key as `G_b(X) * R_beta(X)`.
- Useful support = union_{u in [-T,T]} [u*beta + centered_range(beta)]_N. Star agrees with plain TruncRepeat on this support.
- Garbage support = union over u in [-T-eps,-T-1] union [T+1,T+eps] of (u*beta + centered_range(beta))_N. May contain artifacts.
- Corollary 2 condition: (2T + 1 + epsilon) * beta <= N.

## Implementation

- `thirdparty/TFHEpp/include/metapbs_truncrepeat.hpp` — TruncRepeatStarKey, TruncRepeatStarKeyGen, HomTruncRepeatStarImpl, MetaPBS_TruncRepeatStar.
- `thirdparty/TFHEpp/test/meta_pbs_truncrepeat.cpp` — S1, S2, S2a, S5a, S5b, S3 (HTR comparison), S4 (encrypted MetaPBS), S6-S9 t256 diagnostics, report writer.
- Compile gate: `META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT`.

## Test Stages

- S1 epsilon-zero reduction-to-plain check.
- S2 small-matrix integer oracle (N=32).
- S2a sign convention self-test (subtract<1/64 and subtract<add/4 on two patterns).
- S5a proof-style theorem garbage-safety oracle (blocking for required t64).
- S5b adversarial garbage simulation (diagnostic).
- S3 encrypted HTR plain-vs-star comparison on the spec-required pair matrix.
- S4 encrypted MetaPBS plain-vs-star same-key comparison.

- S6 t256 Star stage attribution.
- S7 measured-noise t256 candidate selector.
- S8 focused t256 encrypted sweep.
- S9 controlled low-noise Star experiment (skipped unless `META_PBS_TRSTAR_LOW_NOISE=1`).
- S10 true uint64-domain K1 Star path (skipped unless `META_PBS_TRUE_UINT64_STAR=1`).

## Strict Star Acceptance

| check | status |
|---|---|
| star_ok | PASS |
| required_ok | PASS |
| required_encrypted_ok | PASS |
| small_matrix_ok | PASS |
| sign_ok | PASS |
| t64_required_pass | PASS |
| htr_useful_support_pass | PASS |
| garbage_safety_pass | PASS |
| alg1_trace_pass | PASS |
| jsonl_validation_pass | PASS |
| final_exit_will_pass | PASS |
| final_exit_reason | PASS |

## Algorithm 1 Trace

- pass_count/total: 92/92.
- max_err: 0.00383802.
- half_gap: 0.0078125.
- min_margin: 0.00397448.
- worst_message: 6.
- worst_stage: BlindRotate0.
- first_fail_detail: none.

## Star Condition Margins

### t64_K1_current t=64

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=16 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=516 garbage_support_size=508 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### t128_K1_candidate t=128

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### t256_K1_T31 t=256

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=3 r*beta-r_next=0 beta>=2_margin=14 epsilon=1 useful_support_size=1008 garbage_support_size=16 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### t256_K2_diagnostic t=256

- i=0 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=12 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=388 garbage_support_size=636 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=516 garbage_support_size=508 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### t512_K2_plaintext t=512

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=14 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=516 garbage_support_size=508 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### t1024_K2_plaintext t=1024

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=15 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=15 useful_support_size=904 garbage_support_size=120 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### t2048_K2_plaintext t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=7 r*beta-r_next=0 beta>=2_margin=14 epsilon=1 useful_support_size=1008 garbage_support_size=16 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=15 useful_support_size=904 garbage_support_size=120 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t64_rank0 t=64

- i=0 N-(2T+1+eps)*beta=384 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=130 garbage_support_size=894 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t64_rank1 t=64

- i=0 N-(2T+1+eps)*beta=384 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=130 garbage_support_size=894 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t64_rank2 t=64

- i=0 N-(2T+1+eps)*beta=368 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=146 garbage_support_size=878 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t64_rank3 t=64

- i=0 N-(2T+1+eps)*beta=368 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=146 garbage_support_size=878 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t64_rank4 t=64

- i=0 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t64_rank5 t=64

- i=0 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t64_rank6 t=64

- i=0 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t64_rank7 t=64

- i=0 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t64_rank8 t=64

- i=0 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=256 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=258 garbage_support_size=766 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t64_rank9 t=64

- i=0 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=256 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=258 garbage_support_size=766 useful_garbage_intersection_empty=yes
- i=2 N-(2T+1+eps)*beta=96 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=418 garbage_support_size=606 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=159

### search_t128_rank0 t=128

- i=0 N-(2T+1+eps)*beta=320 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=196 garbage_support_size=828 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t128_rank1 t=128

- i=0 N-(2T+1+eps)*beta=320 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=196 garbage_support_size=828 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t128_rank2 t=128

- i=0 N-(2T+1+eps)*beta=288 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=228 garbage_support_size=796 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t128_rank3 t=128

- i=0 N-(2T+1+eps)*beta=288 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=228 garbage_support_size=796 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t128_rank4 t=128

- i=0 N-(2T+1+eps)*beta=256 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=260 garbage_support_size=764 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t128_rank5 t=128

- i=0 N-(2T+1+eps)*beta=256 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=260 garbage_support_size=764 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t128_rank6 t=128

- i=0 N-(2T+1+eps)*beta=256 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=260 garbage_support_size=764 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t128_rank7 t=128

- i=0 N-(2T+1+eps)*beta=256 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=260 garbage_support_size=764 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t128_rank8 t=128

- i=0 N-(2T+1+eps)*beta=384 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=130 garbage_support_size=894 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=388 garbage_support_size=636 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t128_rank9 t=128

- i=0 N-(2T+1+eps)*beta=384 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=130 garbage_support_size=894 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=320 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=194 garbage_support_size=830 useful_garbage_intersection_empty=yes
- i=2 N-(2T+1+eps)*beta=224 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=290 garbage_support_size=734 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t256_rank0 t=256

- i=0 N-(2T+1+eps)*beta=192 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=328 garbage_support_size=696 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t256_rank1 t=256

- i=0 N-(2T+1+eps)*beta=192 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=328 garbage_support_size=696 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t256_rank2 t=256

- i=0 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=392 garbage_support_size=632 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t256_rank3 t=256

- i=0 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=392 garbage_support_size=632 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t256_rank4 t=256

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=456 garbage_support_size=568 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t256_rank5 t=256

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=456 garbage_support_size=568 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t256_rank6 t=256

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=456 garbage_support_size=568 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t256_rank7 t=256

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=456 garbage_support_size=568 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t256_rank8 t=256

- i=0 N-(2T+1+eps)*beta=288 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=228 garbage_support_size=796 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=388 garbage_support_size=636 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t256_rank9 t=256

- i=0 N-(2T+1+eps)*beta=400 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=114 garbage_support_size=910 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=352 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=162 garbage_support_size=862 useful_garbage_intersection_empty=yes
- i=2 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=452 garbage_support_size=572 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t512_rank0 t=512

- i=0 N-(2T+1+eps)*beta=192 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=592 garbage_support_size=432 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t512_rank1 t=512

- i=0 N-(2T+1+eps)*beta=192 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=592 garbage_support_size=432 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t512_rank2 t=512

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=720 garbage_support_size=304 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t512_rank3 t=512

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=720 garbage_support_size=304 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t512_rank4 t=512

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=848 garbage_support_size=176 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t512_rank5 t=512

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=848 garbage_support_size=176 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t512_rank6 t=512

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=848 garbage_support_size=176 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t512_rank7 t=512

- i=0 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=848 garbage_support_size=176 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### search_t512_rank8 t=512

- i=0 N-(2T+1+eps)*beta=304 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=212 garbage_support_size=812 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=648 garbage_support_size=376 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t512_rank9 t=512

- i=0 N-(2T+1+eps)*beta=408 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=106 garbage_support_size=918 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=224 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=292 garbage_support_size=732 useful_garbage_intersection_empty=yes
- i=2 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=452 garbage_support_size=572 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank0 t=1024

- i=0 N-(2T+1+eps)*beta=112 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=408 garbage_support_size=616 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=648 garbage_support_size=376 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank1 t=1024

- i=0 N-(2T+1+eps)*beta=112 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=408 garbage_support_size=616 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=712 garbage_support_size=312 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank2 t=1024

- i=0 N-(2T+1+eps)*beta=48 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=472 garbage_support_size=552 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=648 garbage_support_size=376 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank3 t=1024

- i=0 N-(2T+1+eps)*beta=112 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=408 garbage_support_size=616 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank4 t=1024

- i=0 N-(2T+1+eps)*beta=112 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=408 garbage_support_size=616 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank5 t=1024

- i=0 N-(2T+1+eps)*beta=48 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=472 garbage_support_size=552 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=712 garbage_support_size=312 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank6 t=1024

- i=0 N-(2T+1+eps)*beta=240 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=536 garbage_support_size=488 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=648 garbage_support_size=376 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank7 t=1024

- i=0 N-(2T+1+eps)*beta=112 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=408 garbage_support_size=616 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=15 useful_support_size=840 garbage_support_size=184 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank8 t=1024

- i=0 N-(2T+1+eps)*beta=48 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=472 garbage_support_size=552 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t1024_rank9 t=1024

- i=0 N-(2T+1+eps)*beta=412 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=102 garbage_support_size=922 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=240 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=276 garbage_support_size=748 useful_garbage_intersection_empty=yes
- i=2 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank0 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=784 garbage_support_size=240 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=648 garbage_support_size=376 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank1 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=784 garbage_support_size=240 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=712 garbage_support_size=312 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank2 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=912 garbage_support_size=112 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=648 garbage_support_size=376 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank3 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=784 garbage_support_size=240 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank4 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=784 garbage_support_size=240 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank5 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=912 garbage_support_size=112 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=712 garbage_support_size=312 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank6 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=784 garbage_support_size=240 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=64 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=6 epsilon=15 useful_support_size=840 garbage_support_size=184 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank7 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=912 garbage_support_size=112 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=8 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank8 t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=4 r*beta-r_next=0 beta>=2_margin=14 epsilon=7 useful_support_size=912 garbage_support_size=112 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### search_t2048_rank9 t=2048

- i=0 N-(2T+1+eps)*beta=320 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=196 garbage_support_size=828 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=240 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=276 garbage_support_size=748 useful_garbage_intersection_empty=yes
- i=2 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### star_only_t64_K1 t=64

- i=0 N-(2T+1+eps)*beta=384 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=0 epsilon=255 useful_support_size=130 garbage_support_size=894 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### star_only_t128_K1 t=128

- i=0 N-(2T+1+eps)*beta=320 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=2 epsilon=127 useful_support_size=196 garbage_support_size=828 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### star_only_t256_K1 t=256

- i=0 N-(2T+1+eps)*beta=192 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=63 useful_support_size=328 garbage_support_size=696 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### star_only_t512_K1_plaintext t=512

- i=0 N-(2T+1+eps)*beta=128 T-(delta+floor(r/2))=2 r*beta-r_next=0 beta>=2_margin=14 epsilon=15 useful_support_size=656 garbage_support_size=368 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=15

### star_only_t1024_K2_plaintext t=1024

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=15 r*beta-r_next=0 beta>=2_margin=6 epsilon=31 useful_support_size=776 garbage_support_size=248 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=15 useful_support_size=904 garbage_support_size=120 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

### star_only_t2048_K2_plaintext t=2048

- i=0 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=7 r*beta-r_next=0 beta>=2_margin=14 epsilon=1 useful_support_size=1008 garbage_support_size=16 useful_garbage_intersection_empty=yes
- i=1 N-(2T+1+eps)*beta=0 T-(delta+floor(r/2))=0 r*beta-r_next=0 beta>=2_margin=6 epsilon=15 useful_support_size=904 garbage_support_size=120 useful_garbage_intersection_empty=yes
- final r[K]-(2delta[K]+1)=31

## HTR Comparison Summary

| T | beta | eps | pattern | repeats | blocks | plain_max | star_max | p50 | p90 | plain_ms | star_ms | key_ratio | time_ratio | noise_ratio | garbage_max | status |
|---|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
|32|2|15|sparse|1|64|0.00099428|0.00020087|0.00020087|0.00020087|19.99515600|1.23096900|0.06250000|16.24342774|4.94988113|0.46820041|STAR_NOISE_IMPROVED|
|32|2|15|tv_t128_m64|1|64|0.00113476|0.00020859|0.00020859|0.00020859|25.25203400|1.55577300|0.06250000|16.23118154|5.44000835|0.49624036|STAR_NOISE_IMPROVED|
|24|4|15|sparse|1|64|0.00118706|0.00019347|0.00019347|0.00019347|21.70337300|1.11936200|0.06250000|19.38905644|6.13557084|0.46939727|STAR_NOISE_IMPROVED|
|24|4|15|tv_t128_m64|1|64|0.00105587|0.00023088|0.00023088|0.00023088|18.80014400|1.13828700|0.06250000|16.51617211|4.57313584|0.49886214|STAR_NOISE_IMPROVED|
|20|8|15|sparse|1|64|0.00197848|0.00022347|0.00022347|0.00022347|22.61433900|1.13447000|0.06250000|19.93383606|8.85361793|0.47751724|STAR_NOISE_IMPROVED|
|20|8|15|tv_t128_m64|1|64|0.00131626|0.00017712|0.00017712|0.00017712|20.10673400|1.13959900|0.06250000|17.64369221|7.43155772|0.49971559|STAR_NOISE_IMPROVED|
|48|8|7|sparse|1|128|0.00284297|0.00036084|0.00036084|0.00036084|22.38042400|2.66349300|0.12500000|8.40265921|7.87869416|0.48704819|STAR_NOISE_IMPROVED|
|48|8|7|tv_t128_m64|1|128|0.00276925|0.00032462|0.00032462|0.00032462|23.82640200|3.20665400|0.12500000|7.43030024|8.53080423|0.43889306|STAR_NOISE_IMPROVED|
|31|16|1|sparse|1|512|0.00270094|0.00062953|0.00062953|0.00062953|21.37103000|8.80515500|0.50000000|2.42710435|4.29042839|0.49873719|STAR_NOISE_IMPROVED|
|31|16|1|tv_t128_m64|1|512|0.00226158|0.00057421|0.00057421|0.00057421|20.52617900|9.65751900|0.50000000|2.12540912|3.93858202|0.46396321|STAR_NOISE_IMPROVED|

## Encrypted MetaPBS Best Errors

| t | best_plain_max_err | best_star_max_err | half_gap |
|---|---:|---:|---:|
| 64  | 0.00288953 | 0.00176861 | 0.00781250 |
| 128 | 0.00245525 | 0.00239221 | 0.00390625 |
| 256 | 0.00286855 | 0.00143779 | 0.00195312 |

## Selected Cases (best_after_garbage_safety)

| t | case | K | r | beta | T | delta | epsilon | theorem_safe | score |
|---|---|---|---|---|---|---|---|---|---:|
|64|t64_K1_current|1|{32,128}|{4}|{64}|{32,48}|{127}|yes|2048.00000000|
|128|t128_K1_candidate|1|{16,128}|{8}|{48}|{32,48}|{31}|yes|4096.00000000|
|256|t256_K1_T31|1|{8,128}|{16}|{31}|{24,48}|{1}|yes|32768.00000000|
|256|t256_K2_diagnostic|2|{8,32,128}|{4,4}|{48,64}|{32,48,48}|{127,127}|yes|3840.00000000|
|512|t512_K2_plaintext|2|{4,32,128}|{8,4}|{48,64}|{32,48,48}|{31,127}|yes|6144.00000000|
|1024|t1024_K2_plaintext|2|{2,16,128}|{8,8}|{48,56}|{32,48,48}|{31,15}|yes|12288.00000000|
|2048|t2048_K2_plaintext|2|{1,16,128}|{16,8}|{31,56}|{24,48,48}|{1,15}|yes|40960.00000000|
|64|search_t64_rank0|1|{32,64}|{2}|{32}|{16,16}|{255}|yes|1280.00000000|
|64|search_t64_rank1|1|{32,64}|{2}|{32}|{16,24}|{255}|yes|1280.00000000|
|64|search_t64_rank2|1|{32,64}|{2}|{36}|{16,16}|{255}|yes|1312.00000000|
|64|search_t64_rank3|1|{32,64}|{2}|{36}|{16,24}|{255}|yes|1312.00000000|
|64|search_t64_rank4|1|{32,64}|{2}|{40}|{16,16}|{255}|yes|1344.00000000|
|64|search_t64_rank5|1|{32,64}|{2}|{40}|{24,16}|{255}|yes|1344.00000000|
|64|search_t64_rank6|1|{32,64}|{2}|{40}|{16,24}|{255}|yes|1344.00000000|
|64|search_t64_rank7|1|{32,64}|{2}|{40}|{24,24}|{255}|yes|1344.00000000|
|64|search_t64_rank8|2|{32,64,128}|{2,2}|{40,64}|{24,32,48}|{255,255}|yes|2880.00000000|
|64|search_t64_rank9|3|{32,64,128,256}|{2,2,2}|{40,64,104}|{24,32,40,48}|{255,255,255}|yes|4736.00000000|
|128|search_t128_rank0|1|{16,64}|{4}|{24}|{16,16}|{127}|yes|1408.00000000|
|128|search_t128_rank1|1|{16,64}|{4}|{24}|{16,24}|{127}|yes|1408.00000000|
|128|search_t128_rank2|1|{16,64}|{4}|{28}|{16,16}|{127}|yes|1472.00000000|
|128|search_t128_rank3|1|{16,64}|{4}|{28}|{16,24}|{127}|yes|1472.00000000|
|128|search_t128_rank4|1|{16,64}|{4}|{32}|{16,16}|{127}|yes|1536.00000000|
|128|search_t128_rank5|1|{16,64}|{4}|{32}|{24,16}|{127}|yes|1536.00000000|
|128|search_t128_rank6|1|{16,64}|{4}|{32}|{16,24}|{127}|yes|1536.00000000|
|128|search_t128_rank7|1|{16,64}|{4}|{32}|{24,24}|{127}|yes|1536.00000000|
|128|search_t128_rank8|2|{16,32,128}|{2,4}|{32,48}|{24,32,48}|{255,127}|yes|3072.00000000|
|128|search_t128_rank9|3|{16,32,64,128}|{2,2,2}|{32,48,72}|{24,32,40,48}|{255,255,255}|yes|4288.00000000|
|256|search_t256_rank0|1|{8,64}|{8}|{20}|{16,16}|{63}|yes|1664.00000000|
|256|search_t256_rank1|1|{8,64}|{8}|{20}|{16,24}|{63}|yes|1664.00000000|
|256|search_t256_rank2|1|{8,64}|{8}|{24}|{16,16}|{63}|yes|1792.00000000|
|256|search_t256_rank3|1|{8,64}|{8}|{24}|{16,24}|{63}|yes|1792.00000000|
|256|search_t256_rank4|1|{8,64}|{8}|{28}|{16,16}|{63}|yes|1920.00000000|
|256|search_t256_rank5|1|{8,64}|{8}|{28}|{24,16}|{63}|yes|1920.00000000|
|256|search_t256_rank6|1|{8,64}|{8}|{28}|{16,24}|{63}|yes|1920.00000000|
|256|search_t256_rank7|1|{8,64}|{8}|{28}|{24,24}|{63}|yes|1920.00000000|
|256|search_t256_rank8|2|{8,32,128}|{4,4}|{28,48}|{24,32,48}|{127,127}|yes|3264.00000000|
|256|search_t256_rank9|3|{8,16,32,128}|{2,2,4}|{28,40,56}|{24,32,40,48}|{255,255,127}|yes|4512.00000000|
|512|search_t512_rank0|1|{4,64}|{16}|{18}|{16,16}|{15}|yes|3328.00000000|
|512|search_t512_rank1|1|{4,64}|{16}|{18}|{16,24}|{15}|yes|3328.00000000|
|512|search_t512_rank2|1|{4,64}|{16}|{22}|{16,16}|{15}|yes|3840.00000000|
|512|search_t512_rank3|1|{4,64}|{16}|{22}|{16,24}|{15}|yes|3840.00000000|
|512|search_t512_rank4|1|{4,64}|{16}|{26}|{16,16}|{7}|yes|7680.00000000|
|512|search_t512_rank5|1|{4,64}|{16}|{26}|{24,16}|{7}|yes|7680.00000000|
|512|search_t512_rank6|1|{4,64}|{16}|{26}|{16,24}|{7}|yes|7680.00000000|
|512|search_t512_rank7|1|{4,64}|{16}|{26}|{24,24}|{7}|yes|7680.00000000|
|512|search_t512_rank8|2|{4,16,128}|{4,8}|{26,40}|{24,32,48}|{127,31}|yes|5024.00000000|
|512|search_t512_rank9|3|{4,8,32,128}|{2,4,4}|{26,36,56}|{24,32,40,48}|{255,127,127}|yes|4752.00000000|
|1024|search_t1024_rank0|2|{2,16,128}|{8,8}|{25,40}|{24,32,48}|{63,31}|yes|5408.00000000|
|1024|search_t1024_rank1|2|{2,16,128}|{8,8}|{25,44}|{24,32,48}|{63,31}|yes|5664.00000000|
|1024|search_t1024_rank2|2|{2,16,128}|{8,8}|{29,40}|{24,32,48}|{63,31}|yes|5536.00000000|
|1024|search_t1024_rank3|2|{2,16,128}|{8,8}|{25,48}|{24,32,48}|{63,31}|yes|5920.00000000|
|1024|search_t1024_rank4|2|{2,16,128}|{8,8}|{25,48}|{24,40,48}|{63,31}|yes|5920.00000000|
|1024|search_t1024_rank5|2|{2,16,128}|{8,8}|{29,44}|{24,32,48}|{63,31}|yes|5792.00000000|
|1024|search_t1024_rank6|2|{2,16,128}|{8,8}|{33,40}|{24,32,48}|{31,31}|yes|6720.00000000|
|1024|search_t1024_rank7|2|{2,16,128}|{8,8}|{25,52}|{24,40,48}|{63,15}|yes|9504.00000000|
|1024|search_t1024_rank8|2|{2,16,128}|{8,8}|{29,48}|{24,32,48}|{63,31}|yes|6048.00000000|
|1024|search_t1024_rank9|3|{2,4,16,128}|{2,4,8}|{25,34,48}|{24,32,40,48}|{255,127,31}|yes|6888.00000000|
|2048|search_t2048_rank0|2|{1,16,128}|{16,8}|{24,40}|{24,32,48}|{15,31}|yes|7680.00000000|
|2048|search_t2048_rank1|2|{1,16,128}|{16,8}|{24,44}|{24,32,48}|{15,31}|yes|7936.00000000|
|2048|search_t2048_rank2|2|{1,16,128}|{16,8}|{28,40}|{24,32,48}|{7,31}|yes|11776.00000000|
|2048|search_t2048_rank3|2|{1,16,128}|{16,8}|{24,48}|{24,32,48}|{15,31}|yes|8192.00000000|
|2048|search_t2048_rank4|2|{1,16,128}|{16,8}|{24,48}|{24,40,48}|{15,31}|yes|8192.00000000|
|2048|search_t2048_rank5|2|{1,16,128}|{16,8}|{28,44}|{24,32,48}|{7,31}|yes|12032.00000000|
|2048|search_t2048_rank6|2|{1,16,128}|{16,8}|{24,52}|{24,40,48}|{15,15}|yes|11776.00000000|
|2048|search_t2048_rank7|2|{1,16,128}|{16,8}|{28,48}|{24,32,48}|{7,31}|yes|12288.00000000|
|2048|search_t2048_rank8|2|{1,16,128}|{16,8}|{28,48}|{24,40,48}|{7,31}|yes|12288.00000000|
|2048|search_t2048_rank9|3|{1,4,16,128}|{4,4,8}|{24,34,48}|{24,32,40,48}|{127,127,31}|yes|7072.00000000|
|64|star_only_t64_K1|1|{32,64}|{2}|{32}|{16,24}|{255}|yes|1280.00000000|
|128|star_only_t128_K1|1|{16,64}|{4}|{24}|{16,24}|{127}|yes|1408.00000000|
|256|star_only_t256_K1|1|{8,64}|{8}|{20}|{16,24}|{63}|yes|1664.00000000|
|512|star_only_t512_K1_plaintext|1|{4,64}|{16}|{20}|{16,24}|{15}|yes|3584.00000000|
|1024|star_only_t1024_K2_plaintext|2|{2,16,128}|{8,8}|{48,56}|{32,48,48}|{31,15}|yes|12288.00000000|
|2048|star_only_t2048_K2_plaintext|2|{1,16,128}|{16,8}|{31,56}|{24,48,48}|{1,15}|yes|40960.00000000|

## t256 Focused Diagnosis

- Stage attribution rows: 200.
- Stage p90 BR linked-window estimate: 0.00361570.
- Stage p90 Star HTR estimate: 0.00486675.
- Dominant t256 noise source after Star: HTR.

### Linked Stage Attribution

| candidate | LUT | message | repeat | BR0_full | BR0_useful | HTR0_full | HTR0_useful | BR1_full | BR1_center | final | half_gap | margin | dominant | status |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|---|
|search_t256_rank1|identity|0|0|0.00499940|0.00350187|0.48041727|0.00353581|0.48126573|0.00201034|0.00201034|0.00195312|-0.00005721|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|1|0|0.00431144|0.00374641|0.49335727|0.00302537|0.49356642|0.00270018|0.00270018|0.00195312|-0.00074706|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|2|0|0.00364973|0.00363358|0.49552085|0.00263380|0.49619430|0.00227141|0.00227141|0.00195312|-0.00031828|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|3|0|0.00386886|0.00330531|0.49999280|0.00332622|0.49990639|0.00082322|0.00082322|0.00195312|0.00112991|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|63|0|0.00415171|0.00339216|0.49507082|0.00345402|0.49757522|0.00334016|0.00334016|0.00195312|-0.00138704|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|64|0|0.00425869|0.00323644|0.49685191|0.00329198|0.49883537|0.00007818|0.00007818|0.00195312|0.00187495|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|65|0|0.00401413|0.00286105|0.49483662|0.00211093|0.49583406|0.00086482|0.00086482|0.00195312|0.00108830|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|127|0|0.00356625|0.00356625|0.49705211|0.00294202|0.49785699|0.00212484|0.00212484|0.00195312|-0.00017172|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|128|0|0.00462555|0.00353969|0.49998378|0.00285890|0.49996207|0.00201101|0.00201101|0.00195312|-0.00005789|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|129|0|0.00417759|0.00399362|0.49545630|0.00406791|0.49814021|0.00039086|0.00039086|0.00195312|0.00156227|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|191|0|0.00374289|0.00344280|0.49721977|0.00247265|0.49835692|0.00195811|0.00195811|0.00195312|-0.00000499|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|192|0|0.00408866|0.00276915|0.49688805|0.00262610|0.49710350|0.00055580|0.00055580|0.00195312|0.00139732|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|193|0|0.00354204|0.00319759|0.49987745|0.00264777|0.49998874|0.00031914|0.00031914|0.00195312|0.00163398|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|254|0|0.00427660|0.00364737|0.49276623|0.00374211|0.49477268|0.00268058|0.00268058|0.00195312|-0.00072745|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|255|0|0.00443242|0.00314485|0.49409933|0.00317160|0.49435428|0.00029332|0.00029332|0.00195312|0.00165981|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|189|0|0.00416773|0.00293674|0.48896990|0.00275369|0.49053259|0.00255289|0.00255289|0.00195312|-0.00059977|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|17|0|0.00383630|0.00293306|0.48853403|0.00297244|0.48981475|0.00086183|0.00086183|0.00195312|0.00109130|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|27|0|0.00370302|0.00339439|0.49183087|0.00332373|0.49450346|0.00325893|0.00325893|0.00195312|-0.00130581|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|194|0|0.00489105|0.00298343|0.49903393|0.00306268|0.49998533|0.00209482|0.00209482|0.00195312|-0.00014170|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|146|0|0.00391918|0.00358406|0.49931513|0.00364840|0.49983718|0.00157434|0.00157434|0.00195312|0.00037878|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|37|0|0.00415191|0.00375061|0.49657637|0.00242993|0.49658518|0.00016051|0.00016051|0.00195312|0.00179262|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|241|0|0.00427714|0.00273487|0.49753150|0.00241313|0.49870969|0.00076896|0.00076896|0.00195312|0.00118416|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|18|0|0.00534465|0.00274769|0.49888967|0.00205047|0.49952409|0.00210306|0.00210306|0.00195312|-0.00014994|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|identity|102|0|0.00388897|0.00314734|0.49527894|0.00303436|0.49708383|0.00091666|0.00091666|0.00195312|0.00103646|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|identity|115|0|0.00406870|0.00307524|0.48699240|0.00310662|0.48948804|0.00019258|0.00019258|0.00195312|0.00176054|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|0|0|0.00396736|0.00323308|0.49580432|0.00329921|0.49699450|0.00056036|0.00056036|0.00195312|0.00139277|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|1|0|0.00386074|0.00292726|0.48103506|0.00296972|0.48232211|0.00074658|0.00074658|0.00195312|0.00120654|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|2|0|0.00423258|0.00324504|0.49989076|0.00297276|0.49990066|0.00047223|0.00047223|0.00195312|0.00148089|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|3|0|0.00444301|0.00278409|0.47869391|0.00226724|0.47954189|0.00068765|0.00068765|0.00195312|0.00126547|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|63|0|0.00363300|0.00325398|0.49499260|0.00313615|0.49586838|0.00528534|0.00528534|0.00195312|-0.00333221|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|random|64|0|0.00380865|0.00276426|0.49791364|0.00274366|0.49908596|0.00183963|0.00183963|0.00195312|0.00011350|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|65|0|0.00414907|0.00344698|0.49565297|0.00228814|0.49705550|0.00022271|0.00022271|0.00195312|0.00173041|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|127|0|0.00365062|0.00271620|0.49969278|0.00278570|0.49971252|0.00297568|0.00297568|0.00195312|-0.00102255|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|random|128|0|0.00354996|0.00288926|0.49290995|0.00291082|0.49468910|0.00161712|0.00161712|0.00195312|0.00033600|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|129|0|0.00382250|0.00295391|0.49133193|0.00301762|0.49356891|0.00051058|0.00051058|0.00195312|0.00144254|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|191|0|0.00435874|0.00334316|0.49727196|0.00336465|0.49851889|0.00080969|0.00080969|0.00195312|0.00114344|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|192|0|0.00402120|0.00241891|0.49942485|0.00248801|0.49994384|0.00030684|0.00030684|0.00195312|0.00164628|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|193|0|0.00364309|0.00274763|0.49428902|0.00278131|0.49605489|0.00114520|0.00114520|0.00195312|0.00080793|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|254|0|0.00377234|0.00337578|0.48175779|0.00346276|0.48410215|0.00118273|0.00118273|0.00195312|0.00077040|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|255|0|0.00435198|0.00278966|0.48678804|0.00244347|0.48737937|0.00049660|0.00049660|0.00195312|0.00145652|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|189|0|0.00362457|0.00305080|0.49435980|0.00293109|0.49726702|0.00022233|0.00022233|0.00195312|0.00173079|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|17|0|0.00401700|0.00383343|0.49988072|0.00391763|0.49999450|0.00055299|0.00055299|0.00195312|0.00140014|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|27|0|0.00483769|0.00358388|0.49394717|0.00332528|0.49422814|0.00115697|0.00115697|0.00195312|0.00079616|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|194|0|0.00369928|0.00311942|0.49834033|0.00284092|0.49999158|0.00039357|0.00039357|0.00195312|0.00155955|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|146|0|0.00370621|0.00311364|0.49531012|0.00257749|0.49758977|0.00224631|0.00224631|0.00195312|-0.00029318|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|random|37|0|0.00432252|0.00276691|0.49978970|0.00278165|0.49998207|0.00392743|0.00392743|0.00195312|-0.00197431|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank1|random|241|0|0.00404118|0.00269016|0.48887524|0.00227873|0.48985270|0.00028152|0.00028152|0.00195312|0.00167160|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|18|0|0.00440222|0.00333142|0.49509114|0.00291569|0.49702552|0.00090233|0.00090233|0.00195312|0.00105079|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|102|0|0.00405376|0.00288990|0.49376277|0.00292537|0.49553833|0.00073166|0.00073166|0.00195312|0.00122147|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank1|random|115|0|0.00370548|0.00311101|0.49840436|0.00303843|0.49977331|0.00065526|0.00065526|0.00195312|0.00129786|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|0|0|0.00406868|0.00344788|0.16938483|0.00382619|0.17165824|0.00094886|0.00094886|0.00195312|0.00100426|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|1|0|0.00430797|0.00275772|0.47110065|0.00304162|0.47368839|0.00019121|0.00019121|0.00195312|0.00176192|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|2|0|0.00433352|0.00321315|0.13904038|0.00343391|0.14244715|0.00098958|0.00098958|0.00195312|0.00096354|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|3|0|0.00411177|0.00263142|0.44019596|0.00293961|0.44114604|0.00152126|0.00152126|0.00195312|0.00043186|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|63|0|0.00445891|0.00377226|0.48213567|0.00413243|0.48314432|0.00132528|0.00132528|0.00195312|0.00062784|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|64|0|0.00347531|0.00240245|0.37723944|0.00293798|0.37907366|0.00038458|0.00038458|0.00195312|0.00156854|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|65|0|0.00430730|0.00350446|0.12719518|0.00371867|0.12952633|0.00297946|0.00297946|0.00195312|-0.00102633|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|127|0|0.00370542|0.00288170|0.49997538|0.00313995|0.49977099|0.00363479|0.00363479|0.00195312|-0.00168166|FINAL_COEFF|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|128|0|0.00407022|0.00335313|0.01893580|0.00357890|0.02045255|0.00112205|0.00112205|0.00195312|0.00083108|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|129|0|0.00383906|0.00261663|0.42079366|0.00279001|0.42173212|0.00148637|0.00148637|0.00195312|0.00046675|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|191|0|0.00369165|0.00341733|0.49890027|0.00375102|0.49983342|0.00192551|0.00192551|0.00195312|0.00002762|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|192|0|0.00398289|0.00345573|0.37031903|0.00364402|0.37225817|0.00133940|0.00133940|0.00195312|0.00061373|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|193|0|0.00362137|0.00326958|0.24293094|0.00357563|0.24529005|0.00239165|0.00239165|0.00195312|-0.00043853|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|254|0|0.00444678|0.00303622|0.12723426|0.00315715|0.13068149|0.00058098|0.00058098|0.00195312|0.00137215|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|255|0|0.00371140|0.00371140|0.16368347|0.00412073|0.16842850|0.00005798|0.00005798|0.00195312|0.00189515|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|189|0|0.00395071|0.00253503|0.13619601|0.00278863|0.13755384|0.00203277|0.00203277|0.00195312|-0.00007965|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|17|0|0.00440677|0.00313842|0.14428151|0.00345815|0.14564559|0.00206891|0.00206891|0.00195312|-0.00011578|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|27|0|0.00402196|0.00318501|0.34193021|0.00343211|0.34383366|0.00007176|0.00007176|0.00195312|0.00188137|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|194|0|0.00461651|0.00256677|0.19936350|0.00284595|0.20122498|0.00049550|0.00049550|0.00195312|0.00145762|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|146|0|0.00380812|0.00279782|0.05222258|0.00296394|0.05305382|0.00324129|0.00324129|0.00195312|-0.00128817|FINAL_COEFF|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|37|0|0.00390995|0.00275756|0.42234088|0.00310599|0.42438365|0.00061256|0.00061256|0.00195312|0.00134057|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|241|0|0.00415497|0.00316788|0.10122613|0.00381238|0.10211953|0.00066153|0.00066153|0.00195312|0.00129159|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|18|0|0.00434979|0.00290866|0.12470661|0.00309885|0.12694908|0.00117714|0.00117714|0.00195312|0.00077599|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|identity|102|0|0.00467008|0.00356860|0.29986323|0.00376862|0.30267654|0.00477775|0.00477775|0.00195312|-0.00282462|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|identity|115|0|0.00420632|0.00334494|0.03365317|0.00363370|0.03591334|0.00319541|0.00319541|0.00195312|-0.00124229|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|0|0|0.00413141|0.00284739|0.39159734|0.00331075|0.39302958|0.00084357|0.00084357|0.00195312|0.00110956|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|1|0|0.00427032|0.00249942|0.45458870|0.00277317|0.45844869|0.00030041|0.00030041|0.00195312|0.00165271|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|2|0|0.00413058|0.00340015|0.41109813|0.00367805|0.41162480|0.00180683|0.00180683|0.00195312|0.00014630|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|3|0|0.00409111|0.00345607|0.15893722|0.00299253|0.16099935|0.00021556|0.00021556|0.00195312|0.00173756|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|63|0|0.00415917|0.00291305|0.36410978|0.00337569|0.36612958|0.00127338|0.00127338|0.00195312|0.00067974|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|64|0|0.00402119|0.00343318|0.14431947|0.00368457|0.14595513|0.00203190|0.00203190|0.00195312|-0.00007878|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|65|0|0.00371779|0.00297807|0.46392781|0.00336491|0.46455713|0.00004357|0.00004357|0.00195312|0.00190956|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|127|0|0.00413023|0.00403381|0.14108839|0.00437037|0.14234364|0.00130473|0.00130473|0.00195312|0.00064840|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|128|0|0.00424845|0.00375196|0.35246669|0.00394338|0.35378961|0.00202759|0.00202759|0.00195312|-0.00007447|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|129|0|0.00440818|0.00298351|0.03479677|0.00331841|0.03680546|0.00355805|0.00355805|0.00195312|-0.00160492|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|191|0|0.00394717|0.00315228|0.29445499|0.00351894|0.29722800|0.00300608|0.00300608|0.00195312|-0.00105296|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|192|0|0.00432250|0.00250866|0.40994649|0.00295267|0.41106534|0.00207475|0.00207475|0.00195312|-0.00012162|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|193|0|0.00431781|0.00256745|0.14765421|0.00291350|0.14953944|0.00153912|0.00153912|0.00195312|0.00041401|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|254|0|0.00387765|0.00276120|0.18390221|0.00314165|0.18488197|0.00144355|0.00144355|0.00195312|0.00050958|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|255|0|0.00403165|0.00245669|0.15156532|0.00280586|0.15396820|0.00095473|0.00095473|0.00195312|0.00099839|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|189|0|0.00533565|0.00279696|0.37558237|0.00299091|0.37804643|0.00071052|0.00071052|0.00195312|0.00124260|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|17|0|0.00421826|0.00358849|0.21066562|0.00387223|0.21230064|0.00216810|0.00216810|0.00195312|-0.00021497|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|27|0|0.00425517|0.00252457|0.40415137|0.00293868|0.40586585|0.00171100|0.00171100|0.00195312|0.00024212|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|194|0|0.00400004|0.00302044|0.34622770|0.00335186|0.34712912|0.00175751|0.00175751|0.00195312|0.00019562|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|146|0|0.00427842|0.00351893|0.40400863|0.00397616|0.40554779|0.00112985|0.00112985|0.00195312|0.00082327|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|37|0|0.00395722|0.00391861|0.45256244|0.00417895|0.45401563|0.00217072|0.00217072|0.00195312|-0.00021759|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|t256_K1_T31|random|241|0|0.00371403|0.00322816|0.47541248|0.00368494|0.47694457|0.00080882|0.00080882|0.00195312|0.00114430|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|18|0|0.00412016|0.00412016|0.44661681|0.00434202|0.44783511|0.00173128|0.00173128|0.00195312|0.00022184|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|102|0|0.00528225|0.00295551|0.16032697|0.00335036|0.16143231|0.00051832|0.00051832|0.00195312|0.00143480|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|t256_K1_T31|random|115|0|0.00409904|0.00316607|0.22016953|0.00359520|0.22213447|0.00003355|0.00003355|0.00195312|0.00191958|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|0|0|0.00480545|0.00480545|0.49911719|0.00283406|0.49981774|0.00045586|0.00180226|0.00195312|0.00015086|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|1|0|0.00409315|0.00403593|0.49918013|0.00256394|0.49992458|0.00203231|0.00309554|0.00195312|-0.00114242|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|2|0|0.00409312|0.00357670|0.49995895|0.00362715|0.49996417|0.00042485|0.00103337|0.00195312|0.00091976|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|3|0|0.00437281|0.00345335|0.49702278|0.00319330|0.49773730|0.00273135|0.00149520|0.00195312|0.00045793|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|63|0|0.00473352|0.00315373|0.49931458|0.00319411|0.49991870|0.00053134|0.00009804|0.00195312|0.00185508|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|64|0|0.00414342|0.00312073|0.49395894|0.00303927|0.49504695|0.00078014|0.00037153|0.00195312|0.00158160|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|65|0|0.00362635|0.00305747|0.49605842|0.00310427|0.49797113|0.00093261|0.00326990|0.00195312|-0.00131678|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|127|0|0.00345031|0.00317084|0.49975321|0.00324199|0.49999299|0.00175352|0.00080167|0.00195312|0.00115145|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|128|0|0.00379082|0.00295354|0.49629625|0.00266924|0.49787288|0.00042358|0.00459109|0.00195312|-0.00263796|BR_LINKED_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|129|0|0.00432258|0.00336649|0.49905211|0.00315770|0.49995130|0.00215983|0.00223772|0.00195312|-0.00028460|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|191|0|0.00436768|0.00375738|0.49730047|0.00372748|0.49766335|0.00032487|0.00183512|0.00195312|0.00011801|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|192|0|0.00390414|0.00390414|0.49846316|0.00257161|0.49927052|0.00018198|0.00152732|0.00195312|0.00042581|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|193|0|0.00436434|0.00349708|0.49932902|0.00223848|0.49968142|0.00035896|0.00044220|0.00195312|0.00151093|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|254|0|0.00354538|0.00344278|0.49722627|0.00350871|0.49900395|0.00134269|0.00274733|0.00195312|-0.00079420|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|255|0|0.00417195|0.00286622|0.49480655|0.00255817|0.49633627|0.00254021|0.00113998|0.00195312|0.00081315|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|189|0|0.00411558|0.00347733|0.49205050|0.00336500|0.49344769|0.00063567|0.00097536|0.00195312|0.00097777|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|17|0|0.00393974|0.00330055|0.49834903|0.00251453|0.49928624|0.00171887|0.00006613|0.00195312|0.00188700|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|27|0|0.00433400|0.00433400|0.48776952|0.00433460|0.48869639|0.00087279|0.00034211|0.00195312|0.00161102|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|194|0|0.00384773|0.00381463|0.49781290|0.00324315|0.49845222|0.00013109|0.00004172|0.00195312|0.00191141|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|146|0|0.00381155|0.00352369|0.49993146|0.00300313|0.49961849|0.00130396|0.00256261|0.00195312|-0.00060948|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|37|0|0.00425767|0.00299580|0.49902633|0.00286293|0.49976057|0.00008576|0.00003449|0.00195312|0.00191864|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|241|0|0.00440952|0.00363913|0.49628374|0.00364964|0.49760440|0.00113650|0.00349829|0.00195312|-0.00154516|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|identity|18|0|0.00354848|0.00280757|0.49631250|0.00264897|0.49791122|0.00014174|0.00071388|0.00195312|0.00123924|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|102|0|0.00381548|0.00276209|0.49812114|0.00279061|0.49862080|0.00178452|0.00027954|0.00195312|0.00167359|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|identity|115|0|0.00350629|0.00251153|0.49793907|0.00248190|0.49894858|0.00283448|0.00263097|0.00195312|-0.00067784|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|0|0|0.00490037|0.00389375|0.49660368|0.00252734|0.49729836|0.00163819|0.00107820|0.00195312|0.00087492|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|1|0|0.00417019|0.00351202|0.49924969|0.00359082|0.49940693|0.00025035|0.00023532|0.00195312|0.00171780|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|2|0|0.00376951|0.00320788|0.49991789|0.00322052|0.49996674|0.00119762|0.00177263|0.00195312|0.00018050|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|3|0|0.00375675|0.00343236|0.49717525|0.00318594|0.49965012|0.00083297|0.00108827|0.00195312|0.00086486|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|63|0|0.00385280|0.00337245|0.49757955|0.00255087|0.49856779|0.00127764|0.00019184|0.00195312|0.00176128|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|64|0|0.00406453|0.00384995|0.49960189|0.00346669|0.49993275|0.00023160|0.00094063|0.00195312|0.00101250|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|65|0|0.00429102|0.00429102|0.49862798|0.00329132|0.49899280|0.00104385|0.00003820|0.00195312|0.00191493|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|127|0|0.00358483|0.00311978|0.49837037|0.00297111|0.49920161|0.00176909|0.00004419|0.00195312|0.00190893|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|128|0|0.00386578|0.00337862|0.49634102|0.00240986|0.49757591|0.00240394|0.00296930|0.00195312|-0.00101617|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|129|0|0.00401712|0.00311397|0.49838210|0.00254527|0.49982049|0.00232468|0.00051181|0.00195312|0.00144131|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|191|0|0.00380990|0.00295330|0.49714093|0.00300890|0.49837027|0.00344711|0.00013753|0.00195312|0.00181560|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|192|0|0.00408238|0.00291939|0.49957191|0.00268189|0.49999778|0.00276286|0.00327841|0.00195312|-0.00132528|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|193|0|0.00479837|0.00421931|0.49917368|0.00295193|0.49904816|0.00099099|0.00006272|0.00195312|0.00189041|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|254|0|0.00336009|0.00336009|0.49975886|0.00338647|0.49967792|0.00033089|0.00099902|0.00195312|0.00095411|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|255|0|0.00378142|0.00268063|0.49733213|0.00241077|0.49961623|0.00072686|0.00105569|0.00195312|0.00089744|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|189|0|0.00439998|0.00408626|0.49677890|0.00412715|0.49893625|0.00138304|0.00197936|0.00195312|-0.00002623|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|17|0|0.00454067|0.00453912|0.49867942|0.00466828|0.49865365|0.00033859|0.00114267|0.00195312|0.00081046|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|27|0|0.00360594|0.00290359|0.49965261|0.00292839|0.49948476|0.00023314|0.00090434|0.00195312|0.00104878|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|194|0|0.00419685|0.00385692|0.49928248|0.00270463|0.49923952|0.00032294|0.00240494|0.00195312|-0.00045182|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|146|0|0.00405078|0.00354767|0.49621786|0.00300854|0.49626316|0.00049113|0.00199494|0.00195312|-0.00004181|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|37|0|0.00389968|0.00334750|0.49999732|0.00344151|0.49993235|0.00128580|0.00036380|0.00195312|0.00158932|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|241|0|0.00376483|0.00308054|0.49859738|0.00294169|0.49960092|0.00371895|0.00213924|0.00195312|-0.00018612|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank8|random|18|0|0.00412916|0.00368943|0.49973665|0.00373763|0.49979125|0.00093364|0.00102755|0.00195312|0.00092557|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|102|0|0.00370520|0.00370520|0.49880949|0.00314773|0.49881878|0.00020839|0.00036311|0.00195312|0.00159002|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank8|random|115|0|0.00341779|0.00318646|0.49949539|0.00258445|0.49965949|0.00063958|0.00219376|0.00195312|-0.00024064|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|identity|0|0|0.00442227|0.00321178|0.49918011|0.00290743|0.49987734|0.00229036|0.00124490|0.00195312|0.00070822|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|1|0|0.00375794|0.00307735|0.49747906|0.00320604|0.49770740|0.00157927|0.00028724|0.00195312|0.00166588|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|2|0|0.00349380|0.00306323|0.49857205|0.00309229|0.49828524|0.00032029|0.00182130|0.00195312|0.00013183|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|3|0|0.00390269|0.00330696|0.49937695|0.00285240|0.49965184|0.00144052|0.00166546|0.00195312|0.00028767|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|63|0|0.00437778|0.00400796|0.49979408|0.00282861|0.49933075|0.00051566|0.00099574|0.00195312|0.00095738|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|64|0|0.00314110|0.00302192|0.49945868|0.00261706|0.49984623|0.00110240|0.00033136|0.00195312|0.00162177|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|65|0|0.00449651|0.00449651|0.49961311|0.00366655|0.49999239|0.00051629|0.00192952|0.00195312|0.00002361|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|127|0|0.00394852|0.00394852|0.49864398|0.00221703|0.49892477|0.00016739|0.00135733|0.00195312|0.00059579|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|128|0|0.00407190|0.00358288|0.49596022|0.00287986|0.49678869|0.00056571|0.00325647|0.00195312|-0.00130335|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|identity|129|0|0.00345024|0.00296621|0.49959732|0.00271286|0.49896256|0.00047930|0.00048375|0.00195312|0.00146938|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|191|0|0.00388358|0.00388358|0.49981006|0.00399617|0.49982921|0.00013532|0.00197161|0.00195312|-0.00001848|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|identity|192|0|0.00356372|0.00327358|0.49671360|0.00257773|0.49805822|0.00290728|0.00175170|0.00195312|0.00020143|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|193|0|0.00445129|0.00352318|0.49953222|0.00273111|0.49973085|0.00246517|0.00128396|0.00195312|0.00066916|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|254|0|0.00392893|0.00340303|0.49927561|0.00285751|0.49947925|0.00006410|0.00187296|0.00195312|0.00008017|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|255|0|0.00384322|0.00352331|0.49940930|0.00357156|0.49987908|0.00093113|0.00061850|0.00195312|0.00133463|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|189|0|0.00364136|0.00364136|0.49909850|0.00340464|0.49942292|0.00072256|0.00109360|0.00195312|0.00085953|BR_LINKED_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|17|0|0.00458982|0.00357752|0.49940768|0.00320100|0.49998926|0.00059017|0.00453958|0.00195312|-0.00258646|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|identity|27|0|0.00432672|0.00432672|0.49886582|0.00228975|0.49956608|0.00244256|0.00030162|0.00195312|0.00165150|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|194|0|0.00395178|0.00351655|0.49991086|0.00349355|0.49898406|0.00022900|0.00126954|0.00195312|0.00068359|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|146|0|0.00343624|0.00303923|0.49978978|0.00305847|0.49936774|0.00130779|0.00190045|0.00195312|0.00005267|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|37|0|0.00536178|0.00307579|0.49989003|0.00305315|0.49989248|0.00071045|0.00092205|0.00195312|0.00103108|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|241|0|0.00418974|0.00342411|0.49378178|0.00304204|0.49455834|0.00166922|0.00206181|0.00195312|-0.00010869|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|identity|18|0|0.00426355|0.00426355|0.49977371|0.00424897|0.49991698|0.00017074|0.00269974|0.00195312|-0.00074662|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|identity|102|0|0.00381965|0.00334774|0.49793807|0.00309207|0.49961565|0.00162792|0.00030633|0.00195312|0.00164680|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|identity|115|0|0.00348323|0.00348323|0.49686372|0.00322084|0.49727847|0.00072446|0.00238926|0.00195312|-0.00043614|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|0|0|0.00468070|0.00364777|0.49984660|0.00295615|0.49928398|0.00148822|0.00055286|0.00195312|0.00140027|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|1|0|0.00374348|0.00322087|0.49826955|0.00296136|0.49840421|0.00071425|0.00249501|0.00195312|-0.00054188|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|2|0|0.00412811|0.00338479|0.49792089|0.00242344|0.49873626|0.00252322|0.00091360|0.00195312|0.00103952|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|3|0|0.00369595|0.00369595|0.49994474|0.00375331|0.49927297|0.00156022|0.00644939|0.00195312|-0.00449627|FINAL_COEFF|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|63|0|0.00349281|0.00296884|0.49843041|0.00259594|0.49996373|0.00053422|0.00090980|0.00195312|0.00104332|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|64|0|0.00420887|0.00369700|0.49935799|0.00259837|0.49925596|0.00035655|0.00094675|0.00195312|0.00100638|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|65|0|0.00483484|0.00427288|0.49833739|0.00338014|0.49942308|0.00335234|0.00237483|0.00195312|-0.00042171|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|127|0|0.00383673|0.00351568|0.49873352|0.00291265|0.49872029|0.00207563|0.00290848|0.00195312|-0.00095536|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|128|0|0.00496437|0.00391082|0.49580808|0.00292391|0.49683036|0.00222165|0.00266286|0.00195312|-0.00070973|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|129|0|0.00348114|0.00321490|0.49925939|0.00297591|0.49979037|0.00068120|0.00315991|0.00195312|-0.00120679|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|191|0|0.00425742|0.00356353|0.49968394|0.00283834|0.49984934|0.00013924|0.00239987|0.00195312|-0.00044674|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|192|0|0.00416474|0.00416474|0.49730371|0.00408402|0.49863466|0.00089566|0.00034902|0.00195312|0.00160410|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|193|0|0.00445793|0.00361570|0.49950355|0.00337170|0.49999831|0.00153266|0.00048532|0.00195312|0.00146781|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|254|0|0.00417653|0.00417653|0.49999679|0.00312432|0.49993661|0.00048352|0.00203931|0.00195312|-0.00008619|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|255|0|0.00405173|0.00338167|0.49912110|0.00227846|0.49931883|0.00079682|0.00017835|0.00195312|0.00177477|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|189|0|0.00413791|0.00303755|0.49792272|0.00291274|0.49822425|0.00042515|0.00071255|0.00195312|0.00124058|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|17|0|0.00358963|0.00358963|0.49880725|0.00363738|0.49940060|0.00133372|0.00280747|0.00195312|-0.00085435|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|27|0|0.00395808|0.00328493|0.49899194|0.00297740|0.49967715|0.00033167|0.00095176|0.00195312|0.00100137|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|194|0|0.00371455|0.00355192|0.49985824|0.00261485|0.49987700|0.00131668|0.00276993|0.00195312|-0.00081681|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|146|0|0.00401853|0.00388969|0.49863584|0.00363268|0.49985444|0.00201794|0.00318638|0.00195312|-0.00123326|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|37|0|0.00360250|0.00316099|0.49958223|0.00234389|0.49960858|0.00148348|0.00339128|0.00195312|-0.00143815|HTR_USEFUL_WINDOW|STAR_FINAL_NOISE_FAIL|
|search_t256_rank9|random|241|0|0.00380600|0.00348642|0.49925946|0.00347967|0.49967215|0.00273220|0.00042419|0.00195312|0.00152894|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|18|0|0.00474038|0.00311556|0.49866043|0.00315920|0.49927922|0.00284376|0.00150964|0.00195312|0.00044348|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|102|0|0.00348349|0.00340442|0.49559707|0.00279246|0.49661014|0.00077326|0.00116076|0.00195312|0.00079236|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
|search_t256_rank9|random|115|0|0.00394856|0.00317635|0.49864558|0.00303458|0.49873586|0.00084669|0.00042022|0.00195312|0.00153290|HTR_USEFUL_WINDOW|STAR_STAGE_OVER_GAP|
## Measured Candidate Search

| candidate | K | r | beta | T | delta | epsilon | blocks | BR_est | HTR_est | estimated_final_max | margin | selected |
|---|---:|---|---|---|---|---|---:|---:|---:|---:|---:|---|
|t256_K1_T31|1|{8,128}|{16}|{31}|{24,48}|{1}|512|0.00671749|0.00062953|0.00734702|-0.00539389|best_margin+lowest_final+t256_K1_T31|
|t256_K2_diagnostic|2|{8,32,128}|{4,4}|{48,64}|{32,48,48}|{127,127}|16|0.00959576|0.02049966|0.03009542|-0.02814230|no|
|search_t256_rank0|1|{8,64}|{8}|{20}|{16,16}|{63}|16|0.00662682|0.00346276|0.01008958|-0.00813645|top5_fill|
|search_t256_rank1|1|{8,64}|{8}|{20}|{16,24}|{63}|16|0.00633376|0.00346276|0.00979652|-0.00784339|current_K1|
|search_t256_rank2|1|{8,64}|{8}|{24}|{16,16}|{63}|16|0.00662682|0.01562500|0.02225182|-0.02029870|no|
|search_t256_rank3|1|{8,64}|{8}|{24}|{16,24}|{63}|16|0.00662682|0.01562500|0.02225182|-0.02029870|no|
|search_t256_rank4|1|{8,64}|{8}|{28}|{16,16}|{63}|16|0.00662682|0.01562500|0.02225182|-0.02029870|no|
|search_t256_rank5|1|{8,64}|{8}|{28}|{24,16}|{63}|16|0.00662682|0.01562500|0.02225182|-0.02029870|no|
|search_t256_rank6|1|{8,64}|{8}|{28}|{16,24}|{63}|16|0.00662682|0.01562500|0.02225182|-0.02029870|no|
|search_t256_rank7|1|{8,64}|{8}|{28}|{24,24}|{63}|16|0.00662682|0.01562500|0.02225182|-0.02029870|no|
|search_t256_rank8|2|{8,32,128}|{4,4}|{28,48}|{24,32,48}|{127,127}|16|0.00959576|0.00852430|0.01812006|-0.01616694|best_K2|
|search_t256_rank9|3|{8,16,32,128}|{2,2,4}|{28,40,56}|{24,32,40,48}|{255,255,127}|16|0.01310355|0.38222223|0.39532578|-0.39337266|best_K3|
|star_only_t256_K1|1|{8,64}|{8}|{20}|{16,24}|{63}|16|0.00662682|0.00346276|0.01008958|-0.00813645|no|

## Focused t256 Encrypted Sweep

| candidate | K | LUT | theorem_safe | useful_ok | garbage_ok | repeats | total | pass_count | BR_p90 | HTR_p90 | final_p90 | final_max | half_gap | margin | status |
|---|---:|---|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
|t256_K1_T31|1|identity|yes|yes|yes|1|25|20|0.00385469|0.00420072|0.00348377|0.00462976|0.00195312|-0.00267663|NOISE_LIMITED|
|t256_K1_T31|1|random|yes|yes|yes|1|25|21|0.00338104|0.00384733|0.00249088|0.00284757|0.00195312|-0.00089444|NOISE_LIMITED|
|search_t256_rank0|1|identity|yes|yes|yes|1|25|21|0.00346447|0.00343465|0.00225455|0.00293348|0.00195312|-0.00098035|NOISE_LIMITED|
|search_t256_rank0|1|random|yes|yes|yes|1|25|17|0.00350929|0.00370251|0.00278100|0.00341086|0.00195312|-0.00145773|NOISE_LIMITED|
|search_t256_rank1|1|identity|yes|yes|yes|1|25|19|0.00345470|0.00337229|0.00282114|0.00331309|0.00195312|-0.00135996|NOISE_LIMITED|
|search_t256_rank1|1|random|yes|yes|yes|1|25|19|0.00337786|0.00337435|0.00323525|0.00372834|0.00195312|-0.00177521|NOISE_LIMITED|
|search_t256_rank8|2|identity|yes|yes|yes|1|25|16|0.00370163|0.00460820|0.00281987|0.00528588|0.00195312|-0.00333276|NOISE_LIMITED|
|search_t256_rank8|2|random|yes|yes|yes|1|25|18|0.00381397|0.00492847|0.00320874|0.00410322|0.00195312|-0.00215010|NOISE_LIMITED|
|search_t256_rank9|3|identity|yes|yes|yes|1|25|15|0.00386850|0.00547944|0.00420857|0.00467214|0.00195312|-0.00271902|NOISE_LIMITED|
|search_t256_rank9|3|random|yes|yes|yes|1|25|17|0.00380733|0.00536307|0.00362252|0.00536132|0.00195312|-0.00340820|NOISE_LIMITED|

## Low-noise Star Experiment

| candidate | LUT | input_scale | star_key_scale | bk_scale | total | pass_count | BR_p90 | HTR_p90 | final_p90 | final_max | half_gap | margin | status |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
|not_run|none|0.00000000|0.00000000|0.00000000|0|0|0.00000000|0.00000000|0.00000000|0.00000000|0.00195312|0.00000000|available_not_run|

## True uint64-domain K0 Smoke

- Library-level stock cloudkey/EvalKey path: not fully wired for lvl22 MetaPBS.
- Test-local lvl22 + `bkfftgen_alpha` path: K0 qexact smoke not_run.
- K0 qexact smoke is not a complete Algorithm 1 K>=1 reproduction.
- Header path: PASS.
- Encrypted smoke: not_run.
| t | LUT | message | decoded | expected | error | half_gap | margin | status |
|---:|---|---:|---:|---:|---:|---:|---:|---|

## True uint64-domain K1 Star

- Runtime gate: `META_PBS_TRUE_UINT64_STAR=1`.
- Repeat env: `META_PBS_TRUE_UINT64_REPEAT_KEYS` (default smoke=1; `META_PBS_TRUE_UINT64_ROBUST=1` uses 5; `META_PBS_TRUE_UINT64_PROMOTE=1` uses 20 unless overridden).
- Best candidate: not_run.
- Best status: not_run.
- Classification: not_run.
- Promote ready: no.
| candidate | LUT | mask | input_scale | bk_scale | star_scale | repeats | total | pass | p90 | max | half_gap | margin | worst_m | status |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|

### File-change fingerprint

- code: thirdparty/TFHEpp/include/metapbs_truncrepeat.hpp + thirdparty/TFHEpp/test/meta_pbs_truncrepeat.cpp.
- report: experimental/results/meta_pbs_truncrepeat_star_report.md.
- jsonl:  experimental/results/meta_pbs_truncrepeat_star_summary.jsonl.

### qexact promotion summary

- qexact_total/pass: 0/0.
- arbitrary_no_noise total/pass: 0/0.
- arbitrary_with_noise total/pass: 0/0.
- qexact_promote_ready: no.
- full_promote_ready (arbitrary_no_noise 4 LUT x repeats>=20 PASS): no.

### META_PBS_TRUE_UINT64_SINGLE_FAIL_REPRO

- skipped (META_PBS_TRUE_UINT64_FAIL_REPRO not set).

### META_PBS_TRUE_UINT64_FAIL_TRACE_V2

- skipped (META_PBS_TRUE_UINT64_FAIL_TRACE_V2 not set).

### META_PBS_TRUE_UINT64_EPSILON_ABLATION

- skipped (META_PBS_TRUE_UINT64_EPSILON_ABLATION not set; budget reason).

### META_PBS_TRUE_UINT64_FAIL_ALPHA_ABLATION

- skipped (META_PBS_TRUE_UINT64_FAIL_ALPHA_ABLATION not set).

### META_PBS_TRUE_UINT64_INPUT_CAPACITY_TABLE

- INPUT_NOISE_NOT_RUN (META_PBS_TRUE_UINT64_INPUT_CAPACITY not set or skipped_due_to_resource_budget).

# Round-2 promote / capacity / mitigation report

## Parallel runtime

| driver | mode | threads | shard | total | done | wall_ms | cpu_ms_est | notes |
|---|---|---:|---|---:|---:|---:|---:|---|
|promote_replicate|none|1|0/1|40|40|969025|969025|ok|

## PROMOTE replicate table

| rep | candidate | lut | mask | repeat_keys | msgs | total | pass | p50 | p90 | p99 | max | margin | worst_m | worst_rep | status |
|---:|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
|0|t256_u64_K1_T32_b8_e63|identity|qexact_masks|5|127|635|635|0.00000000|0.00000001|0.00000001|0.00000002|0.00195311|169|3|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|identity|arbitrary_masks_no_noise|5|127|635|635|0.00000000|0.00000001|0.00000002|0.00000002|0.00195311|125|2|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|random|qexact_masks|5|127|635|635|0.00000000|0.00000001|0.00000001|0.00000001|0.00195311|122|3|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|random|arbitrary_masks_no_noise|5|127|635|635|0.00000000|0.00000001|0.00000002|0.00000003|0.00195310|200|1|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|affine_3m5|qexact_masks|5|127|635|635|0.00000000|0.00000001|0.00000001|0.00000002|0.00195311|197|2|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|affine_3m5|arbitrary_masks_no_noise|5|127|635|635|0.00000001|0.00000001|0.00000002|0.00000002|0.00195310|190|2|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|step|qexact_masks|5|127|635|635|0.00000000|0.00000001|0.00000001|0.00000001|0.00195311|116|3|PASS_SAFE|
|0|t256_u64_K1_T32_b8_e63|step|arbitrary_masks_no_noise|5|127|635|633|0.00000000|0.00000001|0.00000002|0.29899544|-0.29704231|245|1|FAIL_NOISE_MARGIN|

## PROMOTE aggregate table

| candidate | lut | mask | replicates | total | pass | fail | empirical_fail_rate | rule_of_three | max_err | worst_rep | worst_m | worst_repeat | classification |
|---|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
|t256_u64_K1_T32_b8_e63|affine_3m5|arbitrary_masks_no_noise|1|635|635|0|0.00000000|0.00472441|0.00000002|0|190|2|FULL_PROMOTE_READY|
|t256_u64_K1_T32_b8_e63|affine_3m5|qexact_masks|1|635|635|0|0.00000000|0.00472441|0.00000002|0|197|2|FULL_PROMOTE_READY|
|t256_u64_K1_T32_b8_e63|identity|arbitrary_masks_no_noise|1|635|635|0|0.00000000|0.00472441|0.00000002|0|125|2|FULL_PROMOTE_READY|
|t256_u64_K1_T32_b8_e63|identity|qexact_masks|1|635|635|0|0.00000000|0.00472441|0.00000002|0|169|3|FULL_PROMOTE_READY|
|t256_u64_K1_T32_b8_e63|random|arbitrary_masks_no_noise|1|635|635|0|0.00000000|0.00472441|0.00000003|0|200|1|FULL_PROMOTE_READY|
|t256_u64_K1_T32_b8_e63|random|qexact_masks|1|635|635|0|0.00000000|0.00472441|0.00000001|0|122|3|FULL_PROMOTE_READY|
|t256_u64_K1_T32_b8_e63|step|arbitrary_masks_no_noise|1|635|633|2|0.00314961|0.00472441|0.29899544|0|245|1|STATISTICAL_BK_TRK_TAIL|
|t256_u64_K1_T32_b8_e63|step|qexact_masks|1|635|635|0|0.00000000|0.00472441|0.00000001|0|116|3|FULL_PROMOTE_READY|

## Round-2 final decision

- final_classification: STATISTICAL_BK_TRK_TAIL.
- selected_true_uint64_candidate: not_yet_promoted.
- recommendation: run round-2 promote replicate to obtain a definitive verdict..

## Final Recommendation

- t256 focused best status: NOISE_LIMITED.
- t256 focused best candidate: t256_K1_T31,K=1,r={8,128},beta={16},T={31},delta={24,48},epsilon={1}.
- t256 best plain/star max: 0.00322430 / 0.00284757.
- t256 half gap: 0.00195312.
- Low-noise Star status: available_not_run.
- Recommended next step: tune epsilon/K or implement lower-noise TruncRepeat* key generation.

## Conclusion

- Plain baseline (gate-disabled stages) required_ok=PASS.
- Sign convention test: PASS.
- HTR star useful-support: PASS.
- S5a t64 garbage-safety: PASS.
- t64 encrypted: PASS.
- t128 encrypted (diagnostic): pass.
- t256 encrypted (diagnostic): noise_limited.
- true uint64 K1 Star: not_run classification=not_run promote_ready=no.
- Average plain/star HTR time ratio: 6.84256081 (>1 means star is faster).
- Min star/plain key count ratio (blocks/N): 0.06250000.
- BRModSwitch grep classification: no_code_matches.
- JSONL validation: PASS (ok rows=580).
