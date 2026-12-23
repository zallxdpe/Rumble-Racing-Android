// Own minimal SSE -> ARM layer (clang vector extensions): only what this project uses.
// Works on AArch64 and 32-bit ARMv7-A NEON (armeabi-v7a).
#pragma once
#include <arm_neon.h>
#include <cstdint>
#include <cstring>
typedef float32x4_t __m128;
typedef int64x2_t __m128i;
#if defined(__aarch64__)
typedef float64x2_t __m128d;
#else
// ARMv7 NEON has no float64x2_t; no runtime code uses 128-bit doubles, keep the type for casts.
typedef struct { double v[2]; } __m128d;
#endif
#define RRI static inline __attribute__((always_inline))
#define _MM_SHUFFLE(z, y, x, w) (((z) << 6) | ((y) << 4) | ((x) << 2) | (w))
#define RR_S8(v) vreinterpretq_s8_s64(v)
#define RR_U8(v) vreinterpretq_u8_s64(v)
#define RR_S16(v) vreinterpretq_s16_s64(v)
#define RR_U16(v) vreinterpretq_u16_s64(v)
#define RR_S32(v) vreinterpretq_s32_s64(v)
#define RR_U32(v) vreinterpretq_u32_s64(v)
#define RR_U64(v) vreinterpretq_u64_s64(v)
template <class T> RRI __m128i rr_i(T v) { return (__m128i)v; }
template <class T> RRI __m128 rr_f(T v) { return (__m128)v; }
// casts
RRI __m128 _mm_castsi128_ps(__m128i a) { return rr_f(a); }
RRI __m128i _mm_castps_si128(__m128 a) { return rr_i(a); }
#if defined(__aarch64__)
RRI __m128d _mm_castsi128_pd(__m128i a) { return (__m128d)a; }
RRI __m128i _mm_castpd_si128(__m128d a) { return rr_i(a); }
RRI __m128 _mm_castpd_ps(__m128d a) { return rr_f(a); }
RRI __m128d _mm_castps_pd(__m128 a) { return (__m128d)a; }
#else
RRI __m128d _mm_castsi128_pd(__m128i a) { __m128d d; memcpy(&d, &a, 16); return d; }
RRI __m128i _mm_castpd_si128(__m128d a) { __m128i d; memcpy(&d, &a, 16); return d; }
RRI __m128 _mm_castpd_ps(__m128d a) { __m128 d; memcpy(&d, &a, 16); return d; }
RRI __m128d _mm_castps_pd(__m128 a) { __m128d d; memcpy(&d, &a, 16); return d; }
#endif
// load, store, set
RRI __m128i _mm_load_si128(const __m128i *p) { return vld1q_s64((const int64_t *)p); }
RRI __m128i _mm_loadu_si128(const __m128i *p) { __m128i v; memcpy(&v, p, 16); return v; }
RRI void _mm_store_si128(__m128i *p, __m128i a) { vst1q_s64((int64_t *)p, a); }
RRI void _mm_storeu_si128(__m128i *p, __m128i a) { memcpy(p, &a, 16); }
RRI __m128 _mm_load_ps(const float *p) { return vld1q_f32(p); }
RRI __m128 _mm_loadu_ps(const float *p) { __m128 v; memcpy(&v, p, 16); return v; }
RRI void _mm_store_ps(float *p, __m128 a) { vst1q_f32(p, a); }
RRI void _mm_storeu_ps(float *p, __m128 a) { memcpy(p, &a, 16); }
RRI __m128i _mm_setzero_si128() { return vdupq_n_s64(0); }
RRI __m128 _mm_setzero_ps() { return vdupq_n_f32(0); }
RRI __m128 _mm_set1_ps(float a) { return vdupq_n_f32(a); }
RRI __m128 _mm_set_ps(float d, float c, float b, float a) { return (__m128){a, b, c, d}; }
RRI __m128 _mm_set_ss(float a) { return (__m128){a, 0, 0, 0}; }
RRI __m128i _mm_set1_epi32(int a) { return rr_i(vdupq_n_s32(a)); }
RRI __m128i _mm_set1_epi16(short a) { return rr_i(vdupq_n_s16(a)); }
RRI __m128i _mm_set1_epi8(char a) { return rr_i(vdupq_n_s8(a)); }
RRI __m128i _mm_set1_epi64x(int64_t a) { return vdupq_n_s64(a); }
RRI __m128i _mm_set_epi64x(int64_t b, int64_t a) { return (__m128i){a, b}; }
RRI __m128i _mm_set_epi32(int d, int c, int b, int a) { return rr_i((int32x4_t){a, b, c, d}); }
RRI __m128i _mm_setr_epi32(int a, int b, int c, int d) { return rr_i((int32x4_t){a, b, c, d}); }
RRI __m128i _mm_set_epi16(short h, short g, short f, short e, short d, short c, short b, short a) { return rr_i((int16x8_t){a, b, c, d, e, f, g, h}); }
RRI __m128i _mm_setr_epi8(char a, char b, char c, char d, char e, char f, char g, char h, char i, char j, char k, char l, char m, char n, char o, char p)
{ return rr_i((int8x16_t){(int8_t)a, (int8_t)b, (int8_t)c, (int8_t)d, (int8_t)e, (int8_t)f, (int8_t)g, (int8_t)h, (int8_t)i, (int8_t)j, (int8_t)k, (int8_t)l, (int8_t)m, (int8_t)n, (int8_t)o, (int8_t)p}); }
RRI __m128i _mm_set_epi8(char p, char o, char n, char m, char l, char k, char j, char i, char h, char g, char f, char e, char d, char c, char b, char a)
{ return _mm_setr_epi8(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p); }
RRI __m128i _mm_cvtsi64_si128(int64_t a) { return (__m128i){a, 0}; }
RRI __m128i _mm_cvtsi32_si128(int a) { return rr_i((int32x4_t){a, 0, 0, 0}); }
RRI int64_t _mm_cvtsi128_si64(__m128i a) { return a[0]; }
RRI int _mm_cvtsi128_si32(__m128i a) { return RR_S32(a)[0]; }
RRI float _mm_cvtss_f32(__m128 a) { return a[0]; }
#define _mm_extract_epi64(a, n) ((long long)vgetq_lane_s64((a), (n) & 1))
#define _mm_extract_epi32(a, n) ((int)vgetq_lane_s32(RR_S32(a), (n) & 3))
#define _mm_extract_epi16(a, n) ((int)vgetq_lane_u16(RR_U16(a), (n) & 7))
#define _mm_extract_epi8(a, n) ((int)vgetq_lane_u8(RR_U8(a), (n) & 15))
#define _mm_insert_epi8(a, v, n) rr_i(vsetq_lane_s8((int8_t)(v), RR_S8(a), (n) & 15))
#define _mm_insert_epi16(a, v, n) rr_i(vsetq_lane_s16((int16_t)(v), RR_S16(a), (n) & 7))
#define _mm_insert_epi32(a, v, n) rr_i(vsetq_lane_s32((int32_t)(v), RR_S32(a), (n) & 3))
#define _mm_insert_epi64(a, v, n) vsetq_lane_s64((int64_t)(v), (a), (n) & 1)
// 64-bit element de/interleave: ARMv7 lacks vzipq_s64, and vzip1q/vzip2q are AArch64-only.
#if defined(__aarch64__)
RRI int8x16_t rr_zip1_s8(int8x16_t a, int8x16_t b) { return vzip1q_s8(a, b); }
RRI int8x16_t rr_zip2_s8(int8x16_t a, int8x16_t b) { return vzip2q_s8(a, b); }
RRI int16x8_t rr_zip1_s16(int16x8_t a, int16x8_t b) { return vzip1q_s16(a, b); }
RRI int16x8_t rr_zip2_s16(int16x8_t a, int16x8_t b) { return vzip2q_s16(a, b); }
RRI int32x4_t rr_zip1_s32(int32x4_t a, int32x4_t b) { return vzip1q_s32(a, b); }
RRI int32x4_t rr_zip2_s32(int32x4_t a, int32x4_t b) { return vzip2q_s32(a, b); }
#else
RRI int8x16_t rr_zip1_s8(int8x16_t a, int8x16_t b) { int8x16x2_t r = vzipq_s8(a, b); return r.val[0]; }
RRI int8x16_t rr_zip2_s8(int8x16_t a, int8x16_t b) { int8x16x2_t r = vzipq_s8(a, b); return r.val[1]; }
RRI int16x8_t rr_zip1_s16(int16x8_t a, int16x8_t b) { int16x8x2_t r = vzipq_s16(a, b); return r.val[0]; }
RRI int16x8_t rr_zip2_s16(int16x8_t a, int16x8_t b) { int16x8x2_t r = vzipq_s16(a, b); return r.val[1]; }
RRI int32x4_t rr_zip1_s32(int32x4_t a, int32x4_t b) { int32x4x2_t r = vzipq_s32(a, b); return r.val[0]; }
RRI int32x4_t rr_zip2_s32(int32x4_t a, int32x4_t b) { int32x4x2_t r = vzipq_s32(a, b); return r.val[1]; }
#endif
// logic
RRI __m128i _mm_and_si128(__m128i a, __m128i b) { return vandq_s64(a, b); }
RRI __m128i _mm_or_si128(__m128i a, __m128i b) { return vorrq_s64(a, b); }
RRI __m128i _mm_xor_si128(__m128i a, __m128i b) { return veorq_s64(a, b); }
RRI __m128i _mm_andnot_si128(__m128i a, __m128i b) { return vbicq_s64(b, a); }
RRI __m128 _mm_and_ps(__m128 a, __m128 b) { return rr_f(vandq_s64(rr_i(a), rr_i(b))); }
RRI __m128 _mm_or_ps(__m128 a, __m128 b) { return rr_f(vorrq_s64(rr_i(a), rr_i(b))); }
RRI __m128 _mm_xor_ps(__m128 a, __m128 b) { return rr_f(veorq_s64(rr_i(a), rr_i(b))); }
RRI __m128 _mm_andnot_ps(__m128 a, __m128 b) { return rr_f(vbicq_s64(rr_i(b), rr_i(a))); }
// integer arithmetic
#define RR_OP2(name, fn, cast) RRI __m128i name(__m128i a, __m128i b) { return rr_i(fn(cast(a), cast(b))); }
RR_OP2(_mm_add_epi8, vaddq_s8, RR_S8) RR_OP2(_mm_add_epi16, vaddq_s16, RR_S16) RR_OP2(_mm_add_epi32, vaddq_s32, RR_S32)
RRI __m128i _mm_add_epi64(__m128i a, __m128i b) { return vaddq_s64(a, b); }
RR_OP2(_mm_sub_epi8, vsubq_s8, RR_S8) RR_OP2(_mm_sub_epi16, vsubq_s16, RR_S16) RR_OP2(_mm_sub_epi32, vsubq_s32, RR_S32)
RRI __m128i _mm_sub_epi64(__m128i a, __m128i b) { return vsubq_s64(a, b); }
RR_OP2(_mm_adds_epu8, vqaddq_u8, RR_U8) RR_OP2(_mm_adds_epu16, vqaddq_u16, RR_U16) RR_OP2(_mm_adds_epi8, vqaddq_s8, RR_S8) RR_OP2(_mm_adds_epi16, vqaddq_s16, RR_S16)
RR_OP2(_mm_subs_epu8, vqsubq_u8, RR_U8) RR_OP2(_mm_subs_epu16, vqsubq_u16, RR_U16) RR_OP2(_mm_subs_epi8, vqsubq_s8, RR_S8) RR_OP2(_mm_subs_epi16, vqsubq_s16, RR_S16)
RR_OP2(_mm_mullo_epi16, vmulq_s16, RR_S16) RR_OP2(_mm_mullo_epi32, vmulq_s32, RR_S32)
RR_OP2(_mm_min_epi16, vminq_s16, RR_S16) RR_OP2(_mm_max_epi16, vmaxq_s16, RR_S16) RR_OP2(_mm_min_epi32, vminq_s32, RR_S32) RR_OP2(_mm_max_epi32, vmaxq_s32, RR_S32)
RR_OP2(_mm_cmpeq_epi8, vceqq_s8, RR_S8) RR_OP2(_mm_cmpeq_epi16, vceqq_s16, RR_S16) RR_OP2(_mm_cmpeq_epi32, vceqq_s32, RR_S32)
RR_OP2(_mm_cmpgt_epi8, vcgtq_s8, RR_S8) RR_OP2(_mm_cmpgt_epi16, vcgtq_s16, RR_S16) RR_OP2(_mm_cmpgt_epi32, vcgtq_s32, RR_S32) RR_OP2(_mm_cmplt_epi32, vcltq_s32, RR_S32)
RR_OP2(_mm_unpacklo_epi8, rr_zip1_s8, RR_S8) RR_OP2(_mm_unpackhi_epi8, rr_zip2_s8, RR_S8) RR_OP2(_mm_unpacklo_epi16, rr_zip1_s16, RR_S16) RR_OP2(_mm_unpackhi_epi16, rr_zip2_s16, RR_S16)
RR_OP2(_mm_unpacklo_epi32, rr_zip1_s32, RR_S32) RR_OP2(_mm_unpackhi_epi32, rr_zip2_s32, RR_S32)
RRI __m128i _mm_unpacklo_epi64(__m128i a, __m128i b) { return vcombine_s64(vget_low_s64(a), vget_low_s64(b)); }
RRI __m128i _mm_unpackhi_epi64(__m128i a, __m128i b) { return vcombine_s64(vget_high_s64(a), vget_high_s64(b)); }
RRI __m128i _mm_abs_epi8(__m128i a) { return rr_i(vabsq_s8(RR_S8(a))); }
RRI __m128i _mm_abs_epi16(__m128i a) { return rr_i(vabsq_s16(RR_S16(a))); }
RRI __m128i _mm_abs_epi32(__m128i a) { return rr_i(vabsq_s32(RR_S32(a))); }
RRI __m128i _mm_packs_epi32(__m128i a, __m128i b) { return rr_i(vcombine_s16(vqmovn_s32(RR_S32(a)), vqmovn_s32(RR_S32(b)))); }
RRI __m128i _mm_packs_epi16(__m128i a, __m128i b) { return rr_i(vcombine_s8(vqmovn_s16(RR_S16(a)), vqmovn_s16(RR_S16(b)))); }
RRI __m128i _mm_packus_epi16(__m128i a, __m128i b) { return rr_i(vcombine_u8(vqmovun_s16(RR_S16(a)), vqmovun_s16(RR_S16(b)))); }
// shifts (count may be a variable; counts past the width give zero or sign)
#define RR_SHL(name, fn, dup, cast, w) RRI __m128i name(__m128i a, int n) { return (unsigned)n >= w ? vdupq_n_s64(0) : rr_i(fn(cast(a), dup(n))); }
#define RR_SHR(name, fn, dup, cast, w) RRI __m128i name(__m128i a, int n) { return (unsigned)n >= w ? vdupq_n_s64(0) : rr_i(fn(cast(a), dup(-n))); }
#define RR_SAR(name, fn, dup, cast, w) RRI __m128i name(__m128i a, int n) { return rr_i(fn(cast(a), dup(-((unsigned)n >= w ? (int)w - 1 : n)))); }
RR_SHL(_mm_slli_epi16, vshlq_u16, vdupq_n_s16, RR_U16, 16u) RR_SHL(_mm_slli_epi32, vshlq_u32, vdupq_n_s32, RR_U32, 32u) RR_SHL(_mm_slli_epi64, vshlq_u64, vdupq_n_s64, RR_U64, 64u)
RR_SHR(_mm_srli_epi16, vshlq_u16, vdupq_n_s16, RR_U16, 16u) RR_SHR(_mm_srli_epi32, vshlq_u32, vdupq_n_s32, RR_U32, 32u) RR_SHR(_mm_srli_epi64, vshlq_u64, vdupq_n_s64, RR_U64, 64u)
RR_SAR(_mm_srai_epi16, vshlq_s16, vdupq_n_s16, RR_S16, 16u) RR_SAR(_mm_srai_epi32, vshlq_s32, vdupq_n_s32, RR_S32, 32u)
RRI __m128i rr_bsrl(__m128i a, unsigned n) { unsigned char t[32] = {}; memcpy(t, &a, 16); __m128i r; memcpy(&r, t + (n > 16 ? 16 : n), 16); return r; }
RRI __m128i rr_bsll(__m128i a, unsigned n) { unsigned char t[32] = {}; memcpy(t + 16, &a, 16); __m128i r; memcpy(&r, t + 16 - (n > 16 ? 16 : n), 16); return r; }
#define _mm_bsrli_si128(a, n) rr_bsrl((a), (n))
#define _mm_srli_si128(a, n) rr_bsrl((a), (n))
#define _mm_bslli_si128(a, n) rr_bsll((a), (n))
#define _mm_slli_si128(a, n) rr_bsll((a), (n))
// shuffles
#define _mm_shuffle_ps(a, b, i) ((__m128)__builtin_shufflevector((__m128)(a), (__m128)(b), (i) & 3, ((i) >> 2) & 3, (((i) >> 4) & 3) + 4, (((i) >> 6) & 3) + 4))
#define _mm_shuffle_epi32(a, i) rr_i(__builtin_shufflevector(RR_S32(a), RR_S32(a), (i) & 3, ((i) >> 2) & 3, ((i) >> 4) & 3, ((i) >> 6) & 3))
#define _mm_shufflelo_epi16(a, i) rr_i(__builtin_shufflevector(RR_S16(a), RR_S16(a), (i) & 3, ((i) >> 2) & 3, ((i) >> 4) & 3, ((i) >> 6) & 3, 4, 5, 6, 7))
#define _mm_shufflehi_epi16(a, i) rr_i(__builtin_shufflevector(RR_S16(a), RR_S16(a), 0, 1, 2, 3, ((i) & 3) + 4, (((i) >> 2) & 3) + 4, (((i) >> 4) & 3) + 4, (((i) >> 6) & 3) + 4))
RRI uint8x16_t rr_tbl1q_u8(uint8x16_t t, uint8x16_t idx)
{
#if defined(__aarch64__)
    return vqtbl1q_u8(t, idx);
#else
    // Index bytes are masked to 0..15, so a two-register byte table is exact.
    uint8x8x2_t tt = { vget_low_u8(t), vget_high_u8(t) };
    return vcombine_u8(vtbl2_u8(tt, vget_low_u8(idx)), vtbl2_u8(tt, vget_high_u8(idx)));
#endif
}
RRI __m128i _mm_shuffle_epi8(__m128i a, __m128i b) { return rr_i(rr_tbl1q_u8(RR_U8(a), vandq_u8(RR_U8(b), vdupq_n_u8(0x8F)))); }
RRI __m128i _mm_blendv_epi8(__m128i a, __m128i b, __m128i m) { return rr_i(vbslq_s8(vreinterpretq_u8_s8(vshrq_n_s8(RR_S8(m), 7)), RR_S8(b), RR_S8(a))); }
RRI __m128 _mm_blendv_ps(__m128 a, __m128 b, __m128 m) { return vbslq_f32(vreinterpretq_u32_s32(vshrq_n_s32(vreinterpretq_s32_f32(m), 31)), b, a); }
RRI int _mm_movemask_ps(__m128 a)
{
    const uint32x4_t s = vshlq_u32(vshrq_n_u32(vreinterpretq_u32_f32(a), 31), (int32x4_t){0, 1, 2, 3});
#if defined(__aarch64__)
    return (int)vaddvq_u32(s);
#else
    uint32x2_t t = vpadd_u32(vget_low_u32(s), vget_high_u32(s));
    return (int)vget_lane_u32(vpadd_u32(t, t), 0);
#endif
}
RRI int _mm_movemask_epi8(__m128i a) { unsigned char t[16]; memcpy(t, &a, 16); int r = 0; for (int i = 0; i < 16; ++i) r |= (t[i] >> 7) << i; return r; }
#if defined(__aarch64__)
RRI __m128d _mm_move_sd(__m128d a, __m128d b) { return (__m128d){b[0], a[1]}; }
#else
RRI __m128d _mm_move_sd(__m128d a, __m128d b) { __m128d r = { b.v[0], a.v[1] }; return r; }
#endif
// float
RRI __m128 _mm_add_ps(__m128 a, __m128 b) { return vaddq_f32(a, b); }
RRI __m128 _mm_sub_ps(__m128 a, __m128 b) { return vsubq_f32(a, b); }
RRI __m128 _mm_mul_ps(__m128 a, __m128 b) { return vmulq_f32(a, b); }
#if defined(__aarch64__)
RRI __m128 _mm_div_ps(__m128 a, __m128 b) { return vdivq_f32(a, b); }
RRI __m128 _mm_sqrt_ps(__m128 a) { return vsqrtq_f32(a); }
#else
// ARMv7 NEON has no vector divide/square root: do the same IEEE ops lane by lane.
RRI __m128 _mm_div_ps(__m128 a, __m128 b)
{
    __m128 r;
    r = vsetq_lane_f32(vgetq_lane_f32(a, 0) / vgetq_lane_f32(b, 0), r, 0);
    r = vsetq_lane_f32(vgetq_lane_f32(a, 1) / vgetq_lane_f32(b, 1), r, 1);
    r = vsetq_lane_f32(vgetq_lane_f32(a, 2) / vgetq_lane_f32(b, 2), r, 2);
    r = vsetq_lane_f32(vgetq_lane_f32(a, 3) / vgetq_lane_f32(b, 3), r, 3);
    return r;
}
RRI __m128 _mm_sqrt_ps(__m128 a)
{
    __m128 r;
    r = vsetq_lane_f32(__builtin_sqrtf(vgetq_lane_f32(a, 0)), r, 0);
    r = vsetq_lane_f32(__builtin_sqrtf(vgetq_lane_f32(a, 1)), r, 1);
    r = vsetq_lane_f32(__builtin_sqrtf(vgetq_lane_f32(a, 2)), r, 2);
    r = vsetq_lane_f32(__builtin_sqrtf(vgetq_lane_f32(a, 3)), r, 3);
    return r;
}
#endif
RRI __m128 _mm_min_ps(__m128 a, __m128 b) { return vbslq_f32(vcltq_f32(a, b), a, b); }
RRI __m128 _mm_max_ps(__m128 a, __m128 b) { return vbslq_f32(vcgtq_f32(a, b), a, b); }
RRI __m128 _mm_cmpeq_ps(__m128 a, __m128 b) { return rr_f(vceqq_f32(a, b)); }
RRI __m128 _mm_cmplt_ps(__m128 a, __m128 b) { return rr_f(vcltq_f32(a, b)); }
RRI __m128 _mm_cmpgt_ps(__m128 a, __m128 b) { return rr_f(vcgtq_f32(a, b)); }
RRI __m128 _mm_cmple_ps(__m128 a, __m128 b) { return rr_f(vcleq_f32(a, b)); }
RRI __m128 _mm_cmpge_ps(__m128 a, __m128 b) { return rr_f(vcgeq_f32(a, b)); }
RRI __m128 _mm_cvtepi32_ps(__m128i a) { return vcvtq_f32_s32(RR_S32(a)); }
// x86 returns 0x80000000 for NaN and out-of-range lanes.
RRI __m128i _mm_cvttps_epi32(__m128 a)
{ const uint32x4_t ok = vandq_u32(vcgeq_f32(a, vdupq_n_f32(-2147483648.0f)), vcltq_f32(a, vdupq_n_f32(2147483648.0f))); return rr_i(vbslq_s32(ok, vcvtq_s32_f32(a), vdupq_n_s32((int)0x80000000u))); }
