#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>
#include "cloudkey.hpp"
#include "detwfa.hpp"
#include "gatebootstrapping.hpp"
#include "mulfft.hpp"
#include "params.hpp"
#include "tlwe.hpp"
#include "trgsw.hpp"
#include "trlwe.hpp"
#include "utils.hpp"

namespace TFHEpp {
namespace metapbs {

inline void metapbs_require(bool cond, const std::string& msg) {
    if (!cond) throw std::runtime_error("MetaPBS requirement failed: " + msg);
}

template <class P>
using TorusT = typename P::T;
using i128 = __int128_t;
using u128 = __uint128_t;

template <class Torus>
constexpr int torus_bits() {
    return std::numeric_limits<Torus>::digits;
}

template <class Torus>
inline u128 torus_modulus_u128() {
    return u128(1) << torus_bits<Torus>();
}

inline std::string to_string_i128(i128 value) {
    if (value == 0) return "0";
    bool neg = value < 0;
    u128 mag = neg ? static_cast<u128>(-value) : static_cast<u128>(value);
    std::string out;
    while (mag != 0) {
        out.push_back(static_cast<char>('0' + mag % 10));
        mag /= 10;
    }
    if (neg) out.push_back('-');
    std::reverse(out.begin(), out.end());
    return out;
}

inline std::string to_string_u128(u128 value) {
    if (value == 0) return "0";
    std::string out;
    while (value != 0) {
        out.push_back(static_cast<char>('0' + value % 10));
        value /= 10;
    }
    std::reverse(out.begin(), out.end());
    return out;
}

// ============= A. Centered integer helpers =============
inline int64_t centered_mod(int64_t x, int64_t q) {
    metapbs_require(q > 0, "centered_mod: q <= 0");
    int64_t r = ((x % q) + q) % q;
    if (q == 2) return r;
    int64_t half = q / 2;
    if (r > half || (r == half && q % 2 == 0)) r -= q;
    return r;
}
inline int64_t positive_mod(int64_t x, int64_t q) {
    metapbs_require(q > 0, "positive_mod: q <= 0");
    return ((x % q) + q) % q;
}
inline int64_t min_centered(int64_t q) { return (q == 2) ? 0 : -(q / 2); }
inline std::vector<int64_t> centered_range(int64_t q) {
    std::vector<int64_t> r;
    int64_t lo = min_centered(q), hi = (q - 1) / 2;
    if (q == 2) { lo = 0; hi = 1; }
    for (int64_t i = lo; i <= hi; i++) r.push_back(i);
    return r;
}
inline std::pair<int64_t, int64_t> negacyclic_index_and_sign(int64_t exp, int64_t N) {
    int64_t e = positive_mod(exp, 2 * N);
    return (e < N) ? std::pair{e, (int64_t)1} : std::pair{e - N, (int64_t)-1};
}
template <class T>
inline void negacyclic_add_to_polynomial(std::vector<T>& poly, int64_t exp, T value, int64_t N) {
    auto [idx, sign] = negacyclic_index_and_sign(exp, N);
    if (sign > 0) poly[idx] += value; else poly[idx] -= value;
}
template <class T>
inline std::vector<T> negacyclic_mul_by_X_power(const std::vector<T>& poly, int64_t exp, int64_t N) {
    std::vector<T> result(N, T(0));
    for (int64_t i = 0; i < N; i++) { if (poly[i] == T(0)) continue; negacyclic_add_to_polynomial(result, i + exp, poly[i], N); }
    return result;
}
template <class P>
inline void negacyclic_mul_trlwe_by_X_power(TRLWE<P>& C, int64_t exp) {
    uint32_t a = static_cast<uint32_t>(positive_mod(exp, 2 * static_cast<int64_t>(P::n)));
    if (a == 0) return;
    for (int k = 0; k < P::k + 1; k++) { Polynomial<P> tmp; PolynomialMulByXai<P>(tmp, C[k], a); C[k] = tmp; }
}

// ============= Torus helpers =============
template <class Torus>
Torus encode_torus_mod_t(int64_t x, int64_t t) {
    metapbs_require(t > 0, "encode_torus_mod_t: t <= 0");
    u128 xx = static_cast<u128>(positive_mod(x, t));
    u128 Q = torus_modulus_u128<Torus>();
    u128 y = (xx * Q + static_cast<u128>(t / 2)) / static_cast<u128>(t);
    return static_cast<Torus>(y);
}

template <class Torus>
int64_t decode_torus_mod_t(Torus phase, int64_t t) {
    metapbs_require(t > 0, "decode_torus_mod_t: t <= 0");
    u128 Q = torus_modulus_u128<Torus>();
    u128 y = (static_cast<u128>(phase) * static_cast<u128>(t) + Q / 2) / Q;
    return static_cast<int64_t>(y % static_cast<u128>(t));
}

template <class Torus>
double torus_error_frac_generic(Torus a, Torus b) {
    if constexpr (std::is_same_v<Torus, uint32_t>) {
        return std::abs(static_cast<double>(static_cast<int32_t>(a - b))) / 4294967296.0;
    } else {
        u128 Q = torus_modulus_u128<Torus>();
        u128 d = static_cast<u128>(static_cast<Torus>(a - b));
        u128 centered = std::min(d, Q - d);
        return static_cast<double>(centered) / static_cast<double>(Q);
    }
}
inline int64_t centered_torus_diff_u32(uint32_t a, uint32_t b) { return static_cast<int64_t>(static_cast<int32_t>(a - b)); }
inline double torus_error_frac(uint32_t a, uint32_t b) { return torus_error_frac_generic<uint32_t>(a, b); }
inline uint32_t encode_uint32_mod_t(int64_t x, int64_t t) { return encode_torus_mod_t<uint32_t>(x, t); }
inline int64_t decode_uint32_mod_t(uint32_t phase, int64_t t) { return decode_torus_mod_t<uint32_t>(phase, t); }

// ============= B. HomDivRem =============
// NOTE: HomDivRemRaw quotient is intentionally not reduced modulo qprime.
// The quotient vector feeds directly into BlindRotateQuotient, which
// consumes arbitrary integer exponents via positive_mod(..., 2N).
struct HomDivRemResult { std::vector<int64_t> quotient, remainder; int64_t new_modulus; };
struct HomDivRemResult128 { std::vector<i128> quotient, remainder; u128 new_modulus; };

inline i128 centered_mod_raw(i128 x, u128 q) {
    metapbs_require(q > 0, "centered_mod_raw: q <= 0");
    i128 qi = static_cast<i128>(q);
    i128 r = x % qi;
    if (r < 0) r += qi;
    i128 half = qi / 2;
    if (r > half || (r == half && (q % 2 == 0))) r -= qi;
    return r;
}

inline HomDivRemResult128 HomDivRemRaw128(const std::vector<i128>& raw, u128 current_modulus, u128 qprime) {
    metapbs_require(current_modulus > 0, "HomDivRemRaw128: current_modulus <= 0");
    metapbs_require(qprime > 0, "HomDivRemRaw128: qprime <= 0");
    metapbs_require(current_modulus % qprime == 0,
                   "HomDivRemRaw128: not divisible, cm=" + to_string_u128(current_modulus) +
                       " qp=" + to_string_u128(qprime));
    u128 step_u = current_modulus / qprime;
    i128 step = static_cast<i128>(step_u);
    size_t n = raw.size();
    std::vector<i128> quo(n), rem(n);
    for (size_t i = 0; i < n; i++) {
        rem[i] = centered_mod_raw(raw[i], step_u);
        quo[i] = (raw[i] - rem[i]) / step;
        metapbs_require(raw[i] == step * quo[i] + rem[i],
                        "HomDivRemRaw128: recompose fail i=" + std::to_string(i));
    }
    return {quo, rem, step_u};
}

inline HomDivRemResult HomDivRemRaw(const std::vector<int64_t>& raw, int64_t current_modulus, int64_t qprime) {
    std::vector<i128> raw128(raw.begin(), raw.end());
    auto res128 = HomDivRemRaw128(raw128, static_cast<u128>(current_modulus), static_cast<u128>(qprime));
    metapbs_require(res128.new_modulus <= static_cast<u128>(std::numeric_limits<int64_t>::max()),
                   "HomDivRemRaw: new modulus exceeds int64");
    std::vector<int64_t> quo(raw.size()), rem(raw.size());
    size_t n = raw.size();
    for (size_t i = 0; i < n; i++) {
        quo[i] = static_cast<int64_t>(res128.quotient[i]);
        rem[i] = static_cast<int64_t>(res128.remainder[i]);
    }
    return {quo, rem, static_cast<int64_t>(res128.new_modulus)};
}
template <class P>
inline std::vector<int64_t> tlwe_to_raw_signed(const TLWE<P>& c) {
    size_t len = P::k * P::n + 1; std::vector<int64_t> raw(len);
    for (size_t i = 0; i < len; i++) { using ST = typename std::make_signed<typename P::T>::type; raw[i] = static_cast<int64_t>(static_cast<ST>(c[i])); }
    return raw;
}

template <class Torus>
inline i128 centered_torus_to_i128(Torus value) {
    u128 x = static_cast<u128>(value);
    u128 Q = torus_modulus_u128<Torus>();
    u128 half = Q >> 1;
    if (x < half) return static_cast<i128>(x);
    return -static_cast<i128>(Q - x);
}

template <class P>
inline std::vector<i128> tlwe_to_raw_signed128(const TLWE<P>& c) {
    size_t len = P::k * P::n + 1;
    std::vector<i128> raw(len);
    for (size_t i = 0; i < len; i++) raw[i] = centered_torus_to_i128<typename P::T>(c[i]);
    return raw;
}

inline std::vector<int64_t> quotient_to_i64_checked(const std::vector<i128>& q, const std::string& label) {
    std::vector<int64_t> out(q.size());
    for (size_t i = 0; i < q.size(); i++) {
        metapbs_require(q[i] >= static_cast<i128>(std::numeric_limits<int64_t>::min()) &&
                            q[i] <= static_cast<i128>(std::numeric_limits<int64_t>::max()),
                        label + ": quotient exceeds int64 at i=" + std::to_string(i) +
                            " value=" + to_string_i128(q[i]));
        out[i] = static_cast<int64_t>(q[i]);
    }
    return out;
}

// ============= C. BlindRotateQuotient =============
// IMPORTANT: BlindRotateQuotient must NOT call the vendored BlindRotate or
// BRModSwitch. It directly consumes integer quotient vectors from HomDivRem.
// The vendored BlindRotate applies its own modulus-rounding internally,
// which would double-convert. Cross-checked against vendored BR in tests.
template <class P>
void BlindRotateQuotient(TRLWE<typename P::targetP>& result, const std::vector<int64_t>& cquo, const BootstrappingKeyFFT<P>& bkfft, const Polynomial<typename P::targetP>& tv) {
    constexpr int n = P::domainP::k * P::domainP::n, N = P::targetP::n;
    metapbs_require(static_cast<int>(cquo.size()) == n + 1, "BRQ: cquo.size()=" + std::to_string(cquo.size()) + " expected " + std::to_string(n+1));
    result = {}; PolynomialMulByXai<typename P::targetP>(result[P::targetP::k], tv, static_cast<uint32_t>(positive_mod(-cquo[n], 2*N)));
    for (int i = 0; i < n; i++) { uint32_t a = static_cast<uint32_t>(positive_mod(cquo[i], 2*N)); if (a == 0) continue; CMUXFFTwithPolynomialMulByXaiMinusOne<typename P::targetP>(result, bkfft[i], a); }
}
template <class P>
void BlindRotateQuotient(TRLWE<typename P::targetP>& result, const std::vector<int64_t>& cquo, const BootstrappingKeyFFT<P>& bkfft, const TRLWE<typename P::targetP>& tv) {
    constexpr int n = P::domainP::k * P::domainP::n, N = P::targetP::n;
    metapbs_require(static_cast<int>(cquo.size()) == n + 1, "BRQ TRLWE: cquo size mismatch");
    uint32_t bbar = static_cast<uint32_t>(positive_mod(-cquo[n], 2*N));
    for (int k = 0; k < P::targetP::k + 1; k++) PolynomialMulByXai<typename P::targetP>(result[k], tv[k], bbar);
    for (int i = 0; i < n; i++) { uint32_t a = static_cast<uint32_t>(positive_mod(cquo[i], 2*N)); if (a == 0) continue; CMUXFFTwithPolynomialMulByXaiMinusOne<typename P::targetP>(result, bkfft[i], a); }
}

// ============= D. Test vector construction =============
template <class P>
inline typename P::T encode_torus(int64_t x, int64_t t) {
    return encode_torus_mod_t<typename P::T>(x, t);
}
inline std::vector<int64_t> build_negacyclic_identity_lut(int64_t t) {
    metapbs_require(t > 0 && t % 2 == 0, "build_negacyclic_identity_lut: bad t=" + std::to_string(t));
    std::vector<int64_t> f(t);
    for (int64_t i = 0; i < t/2; i++) { f[i] = i; f[i+t/2] = (t-i)%t; }
    for (int64_t i = 0; i < t/2; i++) metapbs_require(f[i+t/2] == positive_mod(-f[i], t), "negacyclic check");
    return f;
}
inline std::vector<int64_t> build_random_negacyclic_lut(int64_t t, uint64_t seed) {
    metapbs_require(t > 0 && t % 2 == 0, "bad t");
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int64_t> dist(0, t-1);
    std::vector<int64_t> f(t);
    for (int64_t i = 0; i < t/2; i++) { f[i] = dist(rng); f[i+t/2] = positive_mod(-f[i], t); }
    return f;
}
inline std::vector<int64_t> build_affine_negacyclic_lut(int64_t t, int64_t a, int64_t b) {
    metapbs_require(t > 0 && t % 2 == 0, "affine bad t");
    std::vector<int64_t> f(t);
    for (int64_t i = 0; i < t/2; i++) {
        f[i] = positive_mod(a * i + b, t);
        f[i + t/2] = positive_mod(-f[i], t);
    }
    return f;
}
inline std::vector<int64_t> build_step_negacyclic_lut(int64_t t) {
    metapbs_require(t > 0 && t % 2 == 0, "step bad t");
    std::vector<int64_t> f(t);
    for (int64_t i = 0; i < t/2; i++) {
        f[i] = (i < t / 4) ? 0 : (t / 4);
        f[i + t/2] = positive_mod(-f[i], t);
    }
    return f;
}
// Dense edge message set: boundary + edges at quarter points + random
inline std::vector<int> dense_messages_for_t(int64_t t, int random_count = 64) {
    std::set<int> seen;
    auto add = [&](int64_t m) { if (m >= 0 && m < t) seen.insert(static_cast<int>(m)); };
    // boundary
    for (int64_t m : {(int64_t)0, (int64_t)1, (int64_t)2, (int64_t)3, t/4-1, t/4, t/4+1,
                       t/2-1, t/2, t/2+1, 3*t/4-1, 3*t/4, 3*t/4+1, t-2, t-1}) add(m);
    // dense edges around quarter points
    for (int64_t center : {(int64_t)0, t/4, t/2, 3*t/4, t}) {
        for (int64_t d = -8; d <= 8; d++) add(center + d);
    }
    // deterministic random
    std::mt19937 rng(0xDEAD256 ^ static_cast<uint32_t>(t));
    std::uniform_int_distribution<int> dist(0, static_cast<int>(t - 1));
    int attempts = 0;
    const size_t target = seen.size() + static_cast<size_t>(random_count);
    while (seen.size() < target && attempts < random_count * 10) {
        int m = dist(rng);
        seen.insert(m);
        attempts++;
    }
    return std::vector<int>(seen.begin(), seen.end());
}
template <class P>
Polynomial<P> build_testvector_centered(const std::vector<int64_t>& f_table, int64_t t) {
    constexpr int64_t N = P::n;
    metapbs_require(t > 0 && t % 2 == 0, "TV centered: bad t");
    metapbs_require(static_cast<int64_t>(f_table.size()) == t, "TV centered: f_table size");
    metapbs_require((2*N) % t == 0, "TV centered: 2N%t!=0");
    for (int64_t i = 0; i < t/2; i++) metapbs_require(f_table[i+t/2] == positive_mod(-f_table[i], t), "TV negacyclic");
    int64_t r0 = 2*N/t;
    Polynomial<P> tv = {};
    auto cr = centered_range(r0);
    for (int64_t i = 0; i < t/2; i++) {
        typename P::T enc = encode_torus<P>(f_table[i], t);
        int64_t center = 2*N*i/t;
        for (int64_t j : cr) { auto [idx,sign] = negacyclic_index_and_sign(center+j, N); if (sign>0) tv[idx]+=enc; else tv[idx]-=enc; }
    }
    return tv;
}
template <class P>
Polynomial<P> build_testvector_alg1(const std::vector<int64_t>& f_table, int64_t t) {
    constexpr int64_t N = P::n;
    metapbs_require(t > 0 && t % 2 == 0, "TV alg1: bad t");
    metapbs_require(static_cast<int64_t>(f_table.size()) == t, "TV alg1: f_table size");
    metapbs_require((2*N) % t == 0, "TV alg1: 2N%t!=0");
    metapbs_require(N % t == 0, "TV alg1: N%t!=0 (need exact X^{-N/t})");
    for (int64_t i = 0; i < t/2; i++) metapbs_require(f_table[i+t/2] == positive_mod(-f_table[i], t), "TV alg1 negacyclic");
    int64_t r0 = 2*N/t;
    // TV = X^{-N/t} * sum_{i=0}^{t/2-1} encode(f(i),t) * X^{2Ni/t} * sum_{j=0}^{r0-1} X^j
    Polynomial<P> tv = {};
    for (int64_t i = 0; i < t/2; i++) {
        typename P::T enc = encode_torus<P>(f_table[i], t);
        int64_t base = 2*N*i/t;
        for (int64_t j = 0; j < r0; j++) {
            int64_t exp = base + j - N/t;
            auto [idx,sign] = negacyclic_index_and_sign(exp, N);
            if (sign>0) tv[idx]+=enc; else tv[idx]-=enc;
        }
    }
    return tv;
}

// ============= E. Plaintext TruncPad and TruncRepeat =============
// Independent slow oracle: Lift -> Truncate -> pi_beta -> Embed
template <class T>
inline std::vector<T> truncPad_slow(const std::vector<T>& M, int64_t T_val, int64_t beta, int64_t N) {
    // Step 1: Lift all coefficients to exponents in [-(N-1), N-1] with negacyclic sign
    struct Term { int64_t exponent; T coeff; };
    std::vector<Term> lifted;
    for (int64_t idx = 0; idx < N; idx++) {
        if (M[idx] == T(0)) continue;
        int64_t exp; T c;
        if (idx <= (N-1)/2) { exp = idx; c = M[idx]; }
        else { exp = idx - N; c = static_cast<T>(-M[idx]); }
        lifted.push_back({exp, c});
    }
    // Step 2: Truncate to [-T_val, T_val]
    std::vector<Term> truncated;
    for (auto& t : lifted) if (t.exponent >= -T_val && t.exponent <= T_val) truncated.push_back(t);
    // Step 3: pi_beta then embed
    std::vector<T> result(N, T(0));
    for (auto& t : truncated) negacyclic_add_to_polynomial(result, t.exponent * beta, t.coeff, N);
    return result;
}
// Lemma 5 (fast, iterates over j in [-T,T])
template <class T>
inline std::vector<T> truncPad_lemma5(const std::vector<T>& M, int64_t T_val, int64_t beta, int64_t N) {
    std::vector<T> result(N, T(0));
    for (int64_t j = -T_val; j <= T_val; j++) {
        auto [idx, sign] = negacyclic_index_and_sign(j, N);
        T val = (sign > 0) ? M[idx] : static_cast<T>(-M[idx]);
        if (val == T(0)) continue;
        negacyclic_add_to_polynomial(result, j * beta, val, N);
    }
    return result;
}
template <class T>
inline std::vector<T> negacyclic_polymul_slow(const std::vector<T>& a, const std::vector<T>& b, int64_t N) {
    std::vector<T> result(N, T(0));
    for (int64_t i = 0; i < N; i++) { if (a[i]==T(0)) continue; for (int64_t j = 0; j < N; j++) { if (b[j]==T(0)) continue; negacyclic_add_to_polynomial(result, i+j, static_cast<T>(a[i]*b[j]), N); } }
    return result;
}
template <class T>
inline std::vector<T> build_repeat_poly(int64_t beta, int64_t N) {
    std::vector<T> poly(N, T(0));
    for (int64_t k : centered_range(beta)) negacyclic_add_to_polynomial(poly, k, T(1), N);
    return poly;
}
template <class T>
inline std::vector<T> truncRepeat_slow(const std::vector<T>& M, int64_t T_val, int64_t beta, int64_t N) {
    return negacyclic_polymul_slow(truncPad_slow(M, T_val, beta, N), build_repeat_poly<T>(beta, N), N);
}
template <class T>
inline std::vector<T> truncRepeat_lemma5(const std::vector<T>& M, int64_t T_val, int64_t beta, int64_t N) {
    return negacyclic_polymul_slow(truncPad_lemma5(M, T_val, beta, N), build_repeat_poly<T>(beta, N), N);
}

// ============= F. HomTruncRepeat (naive column-method, plain TruncRepeat) =============
// Plain column method. TruncRepeat* (locally-negacyclic grouping, not an
// automorphism-based packing implementation) is implemented separately under
// META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT.
// The column method computes F(B - A*s) = F(B) - sum_i s[i]*F(A*X^i)
// using N external products per call. Subtract convention confirmed by tests.
template <class P> using TruncRepeatKey = std::array<TRGSWFFT<P>, P::n>;
template <class P>
void TruncRepeatKeyGen(TruncRepeatKey<P>& trkey, const Key<P>& key) {
    std::cout << "  TruncRepeatKey: " << P::n << " TRGSWFFT..." << std::endl;
    for (int i = 0; i < static_cast<int>(P::n); i++) {
        Polynomial<P> p = {}; p[0] = key[i];
        trkey[i] = ApplyFFT2trgsw<P>(trgswSymEncrypt<P>(p, P::α, key));
        if ((i+1)%256==0) std::cout << "    " << (i+1) << "/" << P::n << std::endl;
    }
    std::cout << "  TruncRepeatKey done." << std::endl;
}
template <class P>
void HomTruncPadImpl(TRLWE<P>& result, const TRLWE<P>& C, int64_t T_val, int64_t beta, const TruncRepeatKey<P>& trkey, bool subtract_ext) {
    constexpr int N = P::n; result = {};
    { std::vector<typename P::T> B(N); for(int i=0;i<N;i++) B[i]=C[P::k][i]; auto FB=truncPad_lemma5(B,T_val,beta,(int64_t)N); for(int i=0;i<N;i++) result[P::k][i]=FB[i]; }
    for (int i = 0; i < N; i++) {
        Polynomial<P> sA; PolynomialMulByXai<P>(sA, C[0], static_cast<typename P::T>(i));
        std::vector<typename P::T> sv(N); for(int j=0;j<N;j++) sv[j]=sA[j];
        auto tf=truncPad_lemma5(sv,T_val,beta,(int64_t)N);
        TRLWE<P> tmp={}; for(int j=0;j<N;j++) tmp[P::k][j]=tf[j];
        TRLWE<P> ext; trgswfftExternalProduct<P>(ext,tmp,trkey[i]);
        for(int k=0;k<P::k+1;k++) for(int j=0;j<N;j++) { if(subtract_ext) result[k][j]-=ext[k][j]; else result[k][j]+=ext[k][j]; }
    }
}
template <class P> void HomTruncPad(TRLWE<P>& r, const TRLWE<P>& C, int64_t T, int64_t b, const TruncRepeatKey<P>& k) { HomTruncPadImpl<P>(r,C,T,b,k,true); }
template <class P>
void HomTruncRepeatImpl(TRLWE<P>& result, const TRLWE<P>& C, int64_t T_val, int64_t beta, const TruncRepeatKey<P>& trkey, bool sub) {
    constexpr int N = P::n; TRLWE<P> padded; HomTruncPadImpl<P>(padded,C,T_val,beta,trkey,sub);
    Polynomial<P> rp={}; for(int64_t k:centered_range(beta)){auto[i,s]=negacyclic_index_and_sign(k,N);if(s>0)rp[i]+=1;else rp[i]-=1;}
    for(int k=0;k<P::k+1;k++){Polynomial<P> tmp;PolyMul<P>(tmp,padded[k],rp);result[k]=tmp;}
}
template <class P> void HomTruncRepeat(TRLWE<P>& r, const TRLWE<P>& C, int64_t T, int64_t b, const TruncRepeatKey<P>& k) { HomTruncRepeatImpl<P>(r,C,T,b,k,true); }

// ============= G. MetaPBS (Algorithm 1 with plain TruncRepeat) =============
// The stock cloudkey/EvalKey route in this vendored snapshot only wires the
// usual bootstrapping params. The test harness can still exercise a true
// uint64-domain lvl22 path by generating BootstrappingKeyFFT<lvl22param>
// locally and passing it directly into BlindRotateQuotient.
struct MetaPBSParams { int K; int64_t t; std::vector<int64_t> r, beta, T_param, delta; int64_t cmeta; double pfail; };
template <class P>
TLWE<typename P::targetP> MetaPBS_TruncRepeat(const TLWE<typename P::domainP>& c, const std::vector<int64_t>& f_table, const MetaPBSParams& params, const BootstrappingKeyFFT<P>& bkfft, const TruncRepeatKey<typename P::targetP>* tr_key) {
    constexpr int N = P::targetP::n;
    const u128 Q = torus_modulus_u128<typename P::domainP::T>();
    const int K = params.K;
    metapbs_require(K >= 0, "K<0");
    metapbs_require(static_cast<int>(params.r.size()) == K+1, "r.size");
    metapbs_require(static_cast<int>(params.delta.size()) == K+1, "delta.size");
    metapbs_require(static_cast<int>(params.beta.size()) == K, "beta.size");
    metapbs_require(static_cast<int>(params.T_param.size()) == K, "T_param.size");
    metapbs_require(static_cast<int64_t>(f_table.size()) == params.t, "f_table.size");
    Polynomial<typename P::targetP> TV = build_testvector_centered<typename P::targetP>(f_table, params.t);
    auto raw = tlwe_to_raw_signed128<typename P::domainP>(c);
    auto [cquo0_128, crem0, cur_mod] = HomDivRemRaw128(raw, Q, static_cast<u128>(2*N));
    auto cquo0 = quotient_to_i64_checked(cquo0_128, "MetaPBS_TruncRepeat first BR");
    TRLWE<typename P::targetP> Ci; BlindRotateQuotient<P>(Ci, cquo0, bkfft, TV);
    auto crem = crem0; auto current_modulus = cur_mod;
    for (int i = 0; i < K; i++) {
        int64_t Ti=params.T_param[i], betai=params.beta[i], ri=params.r[i];
        metapbs_require((2*Ti+1)*betai <= N, "condition1 i="+std::to_string(i));
        metapbs_require(Ti >= params.delta[i]+ri/2, "condition2 i="+std::to_string(i));
        metapbs_require(params.r[i+1] <= ri*betai, "condition3 i="+std::to_string(i));
        metapbs_require(betai >= 2, "beta<2 i="+std::to_string(i));
        metapbs_require(current_modulus % static_cast<u128>(betai) == 0, "modulus not div by beta i="+std::to_string(i));
        metapbs_require(tr_key != nullptr, "tr_key null for K>0");
        TRLWE<typename P::targetP> Cp; HomTruncRepeat<typename P::targetP>(Cp, Ci, Ti, betai, *tr_key);
        int64_t ds = min_centered(ri*betai) - betai*min_centered(ri) - min_centered(betai);
        if (ds != 0) negacyclic_mul_trlwe_by_X_power<typename P::targetP>(Cp, ds);
        auto [cq128, cr, nm] = HomDivRemRaw128(crem, current_modulus, static_cast<u128>(betai));
        auto cq = quotient_to_i64_checked(cq128, "MetaPBS_TruncRepeat correction BR i=" + std::to_string(i));
        crem=cr; current_modulus=nm;
        TRLWE<typename P::targetP> Cn; BlindRotateQuotient<P>(Cn, cq, bkfft, Cp); Ci=Cn;
    }
    if (K > 0) metapbs_require(params.r[K] >= 2*params.delta[K]+1, "final r condition");
    TLWE<typename P::targetP> out; SampleExtractIndex<typename P::targetP>(out, Ci, 0); return out;
}

// ============= H. Test case descriptor =============
struct MetaPBSTestCase {
    std::string name; int64_t t; int K;
    std::vector<int64_t> r, beta, T, delta;
    std::vector<int> messages;
    bool run_encrypted_k1, run_random_lut_encrypted_k1;
};

inline bool check_and_print_meta_conditions(const MetaPBSTestCase& tc, int64_t N) {
    bool ok = true;
    std::cout << "  [" << tc.name << "] t=" << tc.t << " K=" << tc.K << " r={";
    for (size_t i=0;i<tc.r.size();i++) std::cout<<(i?",":"")<<tc.r[i];
    std::cout << "} beta={"; for (size_t i=0;i<tc.beta.size();i++) std::cout<<(i?",":"")<<tc.beta[i];
    std::cout << "} T={"; for (size_t i=0;i<tc.T.size();i++) std::cout<<(i?",":"")<<tc.T[i];
    std::cout << "} delta={"; for (size_t i=0;i<tc.delta.size();i++) std::cout<<(i?",":"")<<tc.delta[i];
    std::cout << "}" << std::endl;
    if (tc.t <= 0) {
        std::cout << "  r0_max=2N/t=undefined" << std::endl;
        std::cout << "  FAIL: t <= 0" << std::endl;
        ok = false;
    } else {
        std::cout << "  r0_max=2N/t=" << 2*N/tc.t << std::endl;
        if ((2*N)%tc.t!=0) { std::cout << "  FAIL: 2N not divisible by t" << std::endl; ok=false; }
    }
    if (tc.K < 0) {
        std::cout << "  FAIL: K < 0" << std::endl;
        return false;
    }
    if (static_cast<int>(tc.r.size()) != tc.K + 1 ||
        static_cast<int>(tc.delta.size()) != tc.K + 1 ||
        static_cast<int>(tc.beta.size()) != tc.K ||
        static_cast<int>(tc.T.size()) != tc.K) {
        std::cout << "  FAIL: descriptor sizes r=" << tc.r.size()
                  << " beta=" << tc.beta.size()
                  << " T=" << tc.T.size()
                  << " delta=" << tc.delta.size()
                  << " for K=" << tc.K << std::endl;
        return false;
    }
    for (int i=0;i<tc.K;i++) {
        int64_t cond1=(2*tc.T[i]+1)*tc.beta[i], margin1=N-cond1;
        int64_t cond2=tc.delta[i]+tc.r[i]/2, margin2=tc.T[i]-cond2;
        int64_t cond3=tc.r[i]*tc.beta[i], margin3=cond3-tc.r[i+1];
        std::cout << "  i=" << i << ": (2T+1)*b=" << cond1 << "<=N=" << N << " margin=" << margin1
                  << " T>=" << cond2 << " margin=" << margin2
                  << " r*b=" << cond3 << ">=r1=" << tc.r[i+1] << " margin=" << margin3
                  << " beta=" << tc.beta[i] << std::endl;
        if (cond1>N) { std::cout << "  FAIL: (2T+1)*beta > N" << std::endl; ok=false; }
        if (tc.T[i]<cond2) { std::cout << "  FAIL: T < delta+r/2" << std::endl; ok=false; }
        if (tc.r[i+1]>cond3) { std::cout << "  FAIL: r[i+1] > r[i]*beta" << std::endl; ok=false; }
        if (tc.beta[i]<2) { std::cout << "  FAIL: beta<2" << std::endl; ok=false; }
    }
    int64_t final_margin = tc.r[tc.K]-(2*tc.delta[tc.K]+1);
    std::cout << "  final: r[K]=" << tc.r[tc.K] << " >= 2*delta[K]+1=" << (2*tc.delta[tc.K]+1) << " margin=" << final_margin << std::endl;
    if (final_margin<0) { std::cout << "  FAIL: final r condition" << std::endl; ok=false; }
    return ok;
}

// ============= I. TruncRepeat* (Section 4.3, compile-gated) =============
// TruncRepeat* reduces HomTruncRepeat noise by grouping (epsilon+1) consecutive
// secret-key coefficients per block, requiring ceil(N/(epsilon+1)) TRGSW keys.
// Each key encrypts G_b(X) * R_beta(X) where:
//   G_b(X) = sum_{s=0}^{epsilon} S[start+s] * X^{beta*s}
//   R_beta(X) = sum_{h in centered_range(beta)} X^h
// Changed condition (Corollary 2): (2T+1+epsilon)*beta <= N.
// On the useful support, HomTruncRepeatStar equals plain HomTruncRepeat.
// Garbage coefficients may appear outside useful support.
#ifdef META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT

// ---- Support helpers ----

inline std::vector<int64_t> useful_support_truncRepeat(int64_t N, int64_t T_val, int64_t beta) {
    std::set<int64_t> support;
    auto cr = centered_range(beta);
    for (int64_t u = -T_val; u <= T_val; u++)
        for (int64_t h : cr) {
            int64_t idx = positive_mod(u * beta + h, N);
            support.insert(idx);
        }
    return std::vector<int64_t>(support.begin(), support.end());
}

inline std::vector<int64_t> garbage_support_truncRepeatStar(int64_t N, int64_t T_val, int64_t beta, int64_t epsilon) {
    auto useful = useful_support_truncRepeat(N, T_val, beta);
    std::set<int64_t> useful_set(useful.begin(), useful.end());
    std::set<int64_t> garbage;
    auto cr = centered_range(beta);
    // Garbage comes from exponents in [-T-epsilon, -T-1] union [T+1, T+epsilon]
    for (int64_t u = -T_val - epsilon; u <= T_val + epsilon; u++) {
        if (u >= -T_val && u <= T_val) continue; // skip useful range
        for (int64_t h : cr) {
            int64_t idx = positive_mod(u * beta + h, N);
            if (useful_set.count(idx) == 0) garbage.insert(idx);
        }
    }
    return std::vector<int64_t>(garbage.begin(), garbage.end());
}

inline bool star_condition_ok(int64_t N, int64_t T_val, int64_t beta, int64_t epsilon, bool verbose = false) {
    bool ok = true;
    int64_t block_size = epsilon + 1;
    int64_t cond1 = (2 * T_val + 1 + epsilon) * beta;
    if (cond1 > N) {
        if (verbose) std::cout << "  STAR_COND_FAIL: (2T+1+eps)*beta=" << cond1 << " > N=" << N << std::endl;
        ok = false;
    }
    if (N % block_size != 0) {
        if (verbose) std::cout << "  STAR_COND_FAIL: N=" << N << " not divisible by block_size=" << block_size << std::endl;
        ok = false;
    }
    if (beta < 2) {
        if (verbose) std::cout << "  STAR_COND_FAIL: beta=" << beta << " < 2" << std::endl;
        ok = false;
    }
    if (epsilon < 0) {
        if (verbose) std::cout << "  STAR_COND_FAIL: epsilon=" << epsilon << " < 0" << std::endl;
        ok = false;
    }
    if (verbose && ok) {
        int64_t num_blocks = N / block_size;
        int64_t max_eps = N / beta - (2 * T_val + 1);
        std::cout << "  STAR_COND_OK: (2T+1+eps)*beta=" << cond1 << "<=N=" << N
                  << " blocks=" << num_blocks << " max_eps=" << max_eps << std::endl;
    }
    return ok;
}

// ---- Asymmetric truncPad: iterates j in [lo, hi] instead of [-T, T] ----
template <class T>
inline std::vector<T> truncPad_asymmetric(const std::vector<T>& M, int64_t lo, int64_t hi, int64_t beta, int64_t N) {
    std::vector<T> result(N, T(0));
    for (int64_t j = lo; j <= hi; j++) {
        auto [idx, sign] = negacyclic_index_and_sign(j, N);
        T val = (sign > 0) ? M[idx] : static_cast<T>(-M[idx]);
        if (val == T(0)) continue;
        negacyclic_add_to_polynomial(result, j * beta, val, N);
    }
    return result;
}

// ---- TruncRepeatStar data structures ----

struct TruncRepeatStarParams {
    int64_t T, beta, epsilon;
    int64_t block_size() const { return epsilon + 1; }
    int64_t num_blocks(int64_t N) const { return N / block_size(); }
};

template <class P>
struct TruncRepeatStarKey {
    std::vector<TRGSWFFT<P>> blocks;
    int64_t beta;
    int64_t epsilon;
    int64_t block_size;
    int64_t num_blocks;
};

// Key generation: each key encrypts G_b(X) * R_beta(X)
template <class P>
void TruncRepeatStarKeyGen(TruncRepeatStarKey<P>& trkey,
                           const Key<P>& secret,
                           int64_t beta, int64_t epsilon) {
    constexpr int N = P::n;
    int64_t bs = epsilon + 1;
    metapbs_require(N % bs == 0, "TruncRepeatStarKeyGen: N not divisible by block_size");
    metapbs_require(beta >= 2, "TruncRepeatStarKeyGen: beta < 2");
    metapbs_require(epsilon >= 0, "TruncRepeatStarKeyGen: epsilon < 0");
    int64_t nb = N / bs;
    trkey.beta = beta;
    trkey.epsilon = epsilon;
    trkey.block_size = bs;
    trkey.num_blocks = nb;
    trkey.blocks.resize(nb);

    // Build R_beta polynomial
    auto r_beta = build_repeat_poly<typename P::T>(beta, N);

    std::cout << "  TruncRepeatStarKey: " << nb << " blocks (eps=" << epsilon
              << " beta=" << beta << " bs=" << bs << ")..." << std::endl;

    for (int64_t b = 0; b < nb; b++) {
        int64_t start = b * bs;
        // Build grouped secret polynomial: G_b(X) = sum_{s=0}^{eps} S[start+s] * X^{beta*s}
        std::vector<typename P::T> gv(N, typename P::T(0));
        for (int64_t s = 0; s <= epsilon; s++) {
            int64_t idx = start + s;
            if (idx < N && secret[idx] != 0) {
                negacyclic_add_to_polynomial(gv, s * beta,
                    static_cast<typename P::T>(secret[idx]), (int64_t)N);
            }
        }

        // Multiply G_b by R_beta to get K_b = G_b * R_beta
        std::vector<typename P::T> rv(N);
        for (int i = 0; i < N; i++) rv[i] = r_beta[i];
        auto prod = negacyclic_polymul_slow(gv, rv, (int64_t)N);
        Polynomial<P> kb = {};
        for (int i = 0; i < N; i++) kb[i] = prod[i];

        trkey.blocks[b] = ApplyFFT2trgsw<P>(trgswSymEncrypt<P>(kb, P::α, secret));
        if ((b + 1) % 64 == 0 || b + 1 == nb)
            std::cout << "    " << (b + 1) << "/" << nb << std::endl;
    }
    std::cout << "  TruncRepeatStarKey done." << std::endl;
}

// ---- HomTruncRepeatStar implementation ----
// Body: truncRepeat_lemma5(B, T, beta, N) — symmetric, same as plain
// Per block: truncPad_asymmetric(A*X^start, -T-epsilon, T, beta) then external product
// R_beta is already baked into the key, so no final R_beta multiply needed.
template <class P>
void HomTruncRepeatStarImpl(TRLWE<P>& result, const TRLWE<P>& C,
                            int64_t T_val, int64_t beta, int64_t epsilon,
                            const TruncRepeatStarKey<P>& trkey, bool subtract_ext) {
    constexpr int N = P::n;
    int64_t bs = epsilon + 1;
    int64_t nb = N / bs;
    metapbs_require(trkey.num_blocks == nb, "HomTruncRepeatStar: block count mismatch");
    metapbs_require(trkey.epsilon == epsilon, "HomTruncRepeatStar: epsilon mismatch");
    metapbs_require(trkey.beta == beta, "HomTruncRepeatStar: beta mismatch");
    metapbs_require((2 * T_val + 1 + epsilon) * beta <= N,
                    "HomTruncRepeatStar: Corollary 2 condition violated");

    result = {};

    // Body contribution: truncRepeat(B, T, beta) = truncPad(B, T, beta) * R_beta
    // This is the SAME as plain TruncRepeat body — symmetric [-T, T]
    {
        std::vector<typename P::T> B(N);
        for (int i = 0; i < N; i++) B[i] = C[P::k][i];
        auto FB = truncRepeat_lemma5(B, T_val, beta, (int64_t)N);
        for (int i = 0; i < N; i++) result[P::k][i] = FB[i];
    }

    // Secret-side: for each block b, apply truncPad with asymmetric interval
    // The key already contains G_b * R_beta, so we apply truncPad (NOT truncRepeat)
    // with interval [-T-epsilon, T] to the shifted A polynomial.
    int64_t lo = -T_val - epsilon;
    int64_t hi = T_val;

    for (int64_t b = 0; b < nb; b++) {
        int64_t start = b * bs;
        // Shift A by X^start
        Polynomial<P> sA;
        PolynomialMulByXai<P>(sA, C[0], static_cast<typename P::T>(start));
        // Apply asymmetric truncPad
        std::vector<typename P::T> sv(N);
        for (int j = 0; j < N; j++) sv[j] = sA[j];
        auto tf = truncPad_asymmetric(sv, lo, hi, beta, (int64_t)N);
        // Wrap as TRLWE body-only
        TRLWE<P> tmp = {};
        for (int j = 0; j < N; j++) tmp[P::k][j] = tf[j];
        // External product with grouped key
        TRLWE<P> ext;
        trgswfftExternalProduct<P>(ext, tmp, trkey.blocks[b]);
        // Accumulate with sign convention
        for (int k = 0; k < P::k + 1; k++)
            for (int j = 0; j < N; j++) {
                if (subtract_ext) result[k][j] -= ext[k][j];
                else result[k][j] += ext[k][j];
            }
    }
}

template <class P>
void HomTruncRepeatStar(TRLWE<P>& r, const TRLWE<P>& C,
                        int64_t T, int64_t beta, int64_t epsilon,
                        const TruncRepeatStarKey<P>& k) {
    HomTruncRepeatStarImpl<P>(r, C, T, beta, epsilon, k, true);
}

// ---- MetaPBS with TruncRepeat* ----
template <class P>
TLWE<typename P::targetP> MetaPBS_TruncRepeatStar(
    const TLWE<typename P::domainP>& c,
    const std::vector<int64_t>& f_table,
    const MetaPBSParams& params,
    const std::vector<int64_t>& epsilons,
    const BootstrappingKeyFFT<P>& bkfft,
    const TruncRepeatStarKey<typename P::targetP>* star_keys) {
    constexpr int N = P::targetP::n;
    const u128 Q = torus_modulus_u128<typename P::domainP::T>();
    const int K = params.K;
    metapbs_require(K >= 0, "K<0");
    metapbs_require(static_cast<int>(params.r.size()) == K + 1, "r.size");
    metapbs_require(static_cast<int>(params.delta.size()) == K + 1, "delta.size");
    metapbs_require(static_cast<int>(params.beta.size()) == K, "beta.size");
    metapbs_require(static_cast<int>(params.T_param.size()) == K, "T_param.size");
    metapbs_require(static_cast<int>(epsilons.size()) == K, "epsilons.size");
    metapbs_require(static_cast<int64_t>(f_table.size()) == params.t, "f_table.size");

    Polynomial<typename P::targetP> TV = build_testvector_centered<typename P::targetP>(f_table, params.t);
    auto raw = tlwe_to_raw_signed128<typename P::domainP>(c);
    auto [cquo0_128, crem0, cur_mod] = HomDivRemRaw128(raw, Q, static_cast<u128>(2 * N));
    auto cquo0 = quotient_to_i64_checked(cquo0_128, "MetaPBS_TruncRepeatStar first BR");
    TRLWE<typename P::targetP> Ci;
    BlindRotateQuotient<P>(Ci, cquo0, bkfft, TV);
    auto crem = crem0;
    auto current_modulus = cur_mod;

    for (int i = 0; i < K; i++) {
        int64_t Ti = params.T_param[i], betai = params.beta[i], ri = params.r[i];
        int64_t epsi = epsilons[i];
        metapbs_require((2 * Ti + 1 + epsi) * betai <= N,
                        "star condition1 i=" + std::to_string(i));
        metapbs_require(Ti >= params.delta[i] + ri / 2,
                        "condition2 i=" + std::to_string(i));
        metapbs_require(params.r[i + 1] <= ri * betai,
                        "condition3 i=" + std::to_string(i));
        metapbs_require(betai >= 2, "beta<2 i=" + std::to_string(i));
        metapbs_require(current_modulus % static_cast<u128>(betai) == 0,
                        "modulus not div by beta i=" + std::to_string(i));
        metapbs_require(star_keys != nullptr, "star_keys null for K>0");

        TRLWE<typename P::targetP> Cp;
        HomTruncRepeatStar<typename P::targetP>(Cp, Ci, Ti, betai, epsi, star_keys[i]);

        int64_t ds = min_centered(ri * betai) - betai * min_centered(ri) - min_centered(betai);
        if (ds != 0) negacyclic_mul_trlwe_by_X_power<typename P::targetP>(Cp, ds);
        auto [cq128, cr, nm] = HomDivRemRaw128(crem, current_modulus, static_cast<u128>(betai));
        auto cq = quotient_to_i64_checked(cq128, "MetaPBS_TruncRepeatStar correction BR i=" + std::to_string(i));
        crem = cr;
        current_modulus = nm;
        TRLWE<typename P::targetP> Cn;
        BlindRotateQuotient<P>(Cn, cq, bkfft, Cp);
        Ci = Cn;
    }
    if (K > 0) metapbs_require(params.r[K] >= 2 * params.delta[K] + 1, "final r condition");
    TLWE<typename P::targetP> out;
    SampleExtractIndex<typename P::targetP>(out, Ci, 0);
    return out;
}

#endif  // META_PBS_ENABLE_TRUNC_REPEAT_STAR_EXPERIMENT

}  // namespace metapbs
}  // namespace TFHEpp
