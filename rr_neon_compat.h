// rr_neon_compat.h
// Pengganti beberapa intrinsic NEON yang hanya ada di AArch64, untuk armeabi-v7a.
// Belum diuji terhadap source Rumble-Racing-Android. Tambahkan sesuai error compiler.
#pragma once

#if defined(__arm__) && !defined(__aarch64__)
#include <arm_neon.h>
#include <math.h>

static inline float32x4_t rr_vdivq_f32(float32x4_t a, float32x4_t b) {
    return a / b; // dikompilasi jadi 4 pembagian VFP
}

static inline float32x4_t rr_vsqrtq_f32(float32x4_t a) {
    float v[4];
    vst1q_f32(v, a);
    for (int i = 0; i < 4; ++i) v[i] = sqrtf(v[i]);
    return vld1q_f32(v);
}

static inline float rr_vaddvq_f32(float32x4_t a) {
    // urutan (a0+a1)+(a2+a3), sama dengan AArch64
    float32x2_t s = vpadd_f32(vget_low_f32(a), vget_high_f32(a));
    return vget_lane_f32(vpadd_f32(s, s), 0);
}

static inline uint32_t rr_vaddvq_u32(uint32x4_t a) {
    uint32x2_t s = vpadd_u32(vget_low_u32(a), vget_high_u32(a));
    return vget_lane_u32(vpadd_u32(s, s), 0);
}

static inline uint32_t rr_vmaxvq_u32(uint32x4_t a) {
    uint32x2_t s = vpmax_u32(vget_low_u32(a), vget_high_u32(a));
    return vget_lane_u32(vpmax_u32(s, s), 0);
}

static inline uint32_t rr_vminvq_u32(uint32x4_t a) {
    uint32x2_t s = vpmin_u32(vget_low_u32(a), vget_high_u32(a));
    return vget_lane_u32(vpmin_u32(s, s), 0);
}

static inline uint32x4_t rr_vpaddq_u32(uint32x4_t a, uint32x4_t b) {
    return vcombine_u32(vpadd_u32(vget_low_u32(a), vget_high_u32(a)),
                        vpadd_u32(vget_low_u32(b), vget_high_u32(b)));
}

static inline uint32x4_t rr_vzip1q_u32(uint32x4_t a, uint32x4_t b) {
    return vzipq_u32(a, b).val[0];
}
static inline uint32x4_t rr_vzip2q_u32(uint32x4_t a, uint32x4_t b) {
    return vzipq_u32(a, b).val[1];
}
static inline float32x4_t rr_vzip1q_f32(float32x4_t a, float32x4_t b) {
    return vzipq_f32(a, b).val[0];
}
static inline float32x4_t rr_vzip2q_f32(float32x4_t a, float32x4_t b) {
    return vzipq_f32(a, b).val[1];
}

static inline uint8x16_t rr_vqtbl1q_u8(uint8x16_t table, uint8x16_t idx) {
    uint8x8x2_t t = {{vget_low_u8(table), vget_high_u8(table)}};
    return vcombine_u8(vtbl2_u8(t, vget_low_u8(idx)),
                       vtbl2_u8(t, vget_high_u8(idx)));
}

static inline uint16x8_t rr_vmovl_high_u8(uint8x16_t a) {
    return vmovl_u8(vget_high_u8(a));
}

#undef vdivq_f32
#define vdivq_f32 rr_vdivq_f32
#undef vsqrtq_f32
#define vsqrtq_f32 rr_vsqrtq_f32
#undef vaddvq_f32
#define vaddvq_f32 rr_vaddvq_f32
#undef vaddvq_u32
#define vaddvq_u32 rr_vaddvq_u32
#undef vmaxvq_u32
#define vmaxvq_u32 rr_vmaxvq_u32
#undef vminvq_u32
#define vminvq_u32 rr_vminvq_u32
#undef vpaddq_u32
#define vpaddq_u32 rr_vpaddq_u32
#undef vzip1q_u32
#define vzip1q_u32 rr_vzip1q_u32
#undef vzip2q_u32
#define vzip2q_u32 rr_vzip2q_u32
#undef vzip1q_f32
#define vzip1q_f32 rr_vzip1q_f32
#undef vzip2q_f32
#define vzip2q_f32 rr_vzip2q_f32
#undef vqtbl1q_u8
#define vqtbl1q_u8 rr_vqtbl1q_u8
#undef vmovl_high_u8
#define vmovl_high_u8 rr_vmovl_high_u8

#endif
