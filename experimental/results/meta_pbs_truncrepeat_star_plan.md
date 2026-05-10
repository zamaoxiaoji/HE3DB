# TruncRepeat* Implementation Plan

## 1. Goal

Reduce HomTruncRepeat noise, time, and key size relative to the plain column method, while preserving the already-working Algorithm 1 baseline.

- Keep no-BRModSwitch and raw HomDivRem semantics.
- Plain TruncRepeat baseline must remain compilable and passing.
- TruncRepeat* is compile-gated under `META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT`.

## 2. Paper Formula Mapping

### TruncPad* vs TruncPad

TruncPad computes `F(M)` by iterating over coefficients `M[j]` for `j ∈ [-T, T]` and embedding at `j*β`. TruncPad* groups consecutive secret-key coefficients into blocks of size `ε+1`, reducing the number of external products.

### TruncRepeat*

`TruncRepeat*(C, T, β, ε) = TruncPad*(C, T, β, ε) · R_β`

where `R_β = Σ_{k∈[-β/2, β/2-1]} X^k` is the repeat polynomial (same as plain).

### Epsilon Grouping

The secret key `s = (s_0, ..., s_{N-1})` is partitioned into blocks of size `ε+1`:
```
Block_g = { s_{g(ε+1)}, s_{g(ε+1)+1}, ..., s_{g(ε+1)+ε} }
```
for `g = 0, 1, ..., ⌈N/(ε+1)⌉-1`.

Each block is encrypted as a single TRGSW/RLev key:
```
TRK*[g] = TRGSW( Σ_{j=0}^{ε} s_{g(ε+1)+j} · X^{jβ} )
```

### Useful vs Garbage Coefficient Support

After TruncPad*, the polynomial has:
- **Useful support**: coefficients at positions `j*β` for `j ∈ [-T, T]` — these match plain TruncPad.
- **Garbage support**: coefficients at positions `j*β + δ` for `δ ∈ [1, ε]` — these are artifacts of the grouped key and do not affect the useful support.

After multiplying by `R_β`, the useful coefficients spread to fill the target support, and garbage coefficients partially cancel.

### Changed Theorem 2 Condition

Plain: `(2T + 1) · β ≤ N`
Star:  `(2T + 1 + ε) · β ≤ N`

This is more restrictive — larger ε means smaller T or larger N.

## 3. API Feasibility in HE3DB Vendored TFHEpp

### TRGSW Encryption

Current `TruncRepeatKeyGen` uses:
```cpp
Polynomial<P> p = {}; p[0] = key[i];
trkey[i] = ApplyFFT2trgsw<P>(trgswSymEncrypt<P>(p, P::α, key));
```

For TruncRepeat*, the grouped polynomial is:
```cpp
Polynomial<P> p = {};
for (int j = 0; j <= epsilon; j++) {
    int idx = g * (epsilon + 1) + j;
    if (idx < N) p[j * beta % N] = key[idx];  // with negacyclic wrapping
}
trkey_star[g] = ApplyFFT2trgsw<P>(trgswSymEncrypt<P>(p, P::α, key));
```

This uses the same `trgswSymEncrypt` and `ApplyFFT2trgsw` APIs — **feasible**.

### External Product

Same `trgswfftExternalProduct` as plain — **no API change needed**.

### Key Size Reduction

Plain: N = 1024 TRGSWFFT keys
Star:  ⌈N/(ε+1)⌉ keys

| ε | Keys | Reduction |
|---|---|---|
| 1 | 512 | 2× |
| 3 | 256 | 4× |
| 7 | 128 | 8× |
| 15 | 64 | 16× |
| 31 | 32 | 32× |
| 63 | 16 | 64× |

## 4. Proposed Data Structures

```cpp
#ifdef META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT

struct TruncRepeatStarParams {
    int64_t T, beta, epsilon;
};

template <class P>
struct TruncRepeatStarKey {
    std::vector<TRGSWFFT<P>> keys;  // ceil(N/(epsilon+1)) grouped keys
    int64_t epsilon;
    int64_t beta;
};

template <class P>
void TruncRepeatStarKeyGen(TruncRepeatStarKey<P>& trkey,
                           const Key<P>& key,
                           int64_t epsilon, int64_t beta);

template <class P>
void HomTruncRepeatStar(TRLWE<P>& result,
                        const TRLWE<P>& C,
                        int64_t T_val, int64_t beta, int64_t epsilon,
                        const TruncRepeatStarKey<P>& trkey);
#endif
```

## 5. Test Plan

1. **Plaintext TruncRepeat* useful-coefficient equality**: For each test pattern, verify that useful coefficients (at multiples of β) match plain TruncRepeat exactly.
2. **Garbage support diagnostics**: Print garbage coefficient magnitudes.
3. **HomTruncRepeatStar decrypt/compare**: Decrypt and compare useful support against plain TruncRepeat reference.
4. **MetaPBS with TruncRepeatStar**: Run Algorithm 1 with star for selected t128/t256 candidates.
5. **Noise comparison**: plain HTR max_err vs star HTR max_err for same test vector.

## 6. First Candidate Epsilons

### t64 (search_t64_rank1): T=32, β=2
- max_epsilon = 1024/2 - (2·32+1) = 512 - 65 = 447
- Star condition: (2·32+1+ε)·2 ≤ 1024
- Candidates where (ε+1)|N: ε ∈ {1, 3, 7, 15, 31, 63, 127, 255}
- Suggested start: ε=15 → 64 keys, (65+15)·2=160 ≤ 1024 ✓

### t128 (search_t128_rank1): T=24, β=4
- max_epsilon = 1024/4 - (2·24+1) = 256 - 49 = 207
- Star condition: (49+ε)·4 ≤ 1024
- Candidates: ε ∈ {1, 3, 7, 15, 31, 63, 127}
- Suggested start: ε=15 → 64 keys, (49+15)·4=256 ≤ 1024 ✓

### t256 (search_t256_rank0): T=20, β=8
- max_epsilon = 1024/8 - (2·20+1) = 128 - 41 = 87
- Star condition: (41+ε)·8 ≤ 1024
- Candidates: ε ∈ {1, 3, 7, 15, 31, 63}
- Suggested start: ε=15 → 64 keys, (41+15)·8=448 ≤ 1024 ✓

## 7. Acceptance Criteria

1. Plain baseline still passes all required tests.
2. Star plaintext useful-support equivalence passes for all selected candidates.
3. HomTruncRepeatStar max_err < plain HomTruncRepeat max_err for t128/t256 patterns.
4. Encrypted t128 becomes `PASS_SAFE` under repeat3 with TruncRepeat*.
5. Encrypted t256 either passes or shows a materially improved noise margin.

## 8. Risk Assessment

- **Low risk**: Key generation uses existing TRGSW API with a different plaintext polynomial.
- **Medium risk**: Garbage coefficient interaction with the repeat polynomial may not fully cancel — needs empirical validation.
- **Low risk**: The column-method loop changes from N iterations to ⌈N/(ε+1)⌉ iterations — same external product API.
- **Zero risk to baseline**: Compile-gated behind `META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT`.
