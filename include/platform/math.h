/* Platform wrapper: float maths the game inlines. See docs/portability.md.
 *
 * KH1 takes square roots with a bare `sqrt.s` (49 of the 53 in the ELF have
 * no NaN check, which a call to sqrtf would add), so the original source
 * used an inline: PlatSqrtf reproduces it on the PS2 build. */
#ifndef KH1_PLATFORM_MATH_H
#define KH1_PLATFORM_MATH_H

#include "common.h"

#ifdef KH1_PS2
static inline f32 PlatSqrtf(f32 x) {
    f32 r;
    __asm__ volatile("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#else
/* The EE's `sqrt.s` of a negative number is the root of its magnitude (the FPU has no NaN; it only raises the
 * invalid flag), and the game leans on it: the script library's jump (vm_lib.c func_001d2c68) takes
 * sqrt(height + drop), negative when the landing point lies further below than the jump is high, and the IEEE
 * root's NaN went into the jump's speed and from there into the entity's position (the port's Destiny Islands:
 * the second morning's first event, the player's position a NaN from then on and the picture black).
 * platform/vu.h's PlatVu0Sqrt does the same for the VU's root. */
static __inline__ f32 PlatSqrtf(f32 x) { return __builtin_sqrtf(__builtin_fabsf(x)); }
#endif

/* 2026-12-03 (docs/black-after-scenes.md "Wonderland, 0.0.247"): the EE's `div.s`.  Its FPU has no infinity or NaN: a
 * quotient by 0 (0 / 0 too) is the largest float with the operands' signs' XOR (PCSX2's COP1 DIV_S), and an overflow
 * is the largest float too.  The port's IEEE division gives an infinity or a NaN, which a later compare lets through
 * (vecutil.c func_00121748's clamp of dot / (|a| |b|) to [-1, 1]: a zero vector made it a NaN, so acosf's angle and the
 * field camera's pull went another way than on the PS2).  For the divisions the game relies on: PS2 build, a plain / */
#ifdef KH1_PS2
#define PlatDivf(a, b) ((a) / (b))
#else
static __inline__ f32 PlatDivf(f32 a, f32 b) {
    union { f32 f; u32 u; } x, y, r;
    x.f = a;
    y.f = b;
    if (!(y.u & 0x7F800000u) || !(x.u & 0x7F800000u)) { /* (a zero or a denormal, which the EE reads as 0) */
        if (!(y.u & 0x7F800000u)) {
            r.u = ((x.u ^ y.u) & 0x80000000u) | 0x7F7FFFFFu;
            return r.f;
        }
        r.u = (x.u ^ y.u) & 0x80000000u;
        return r.f;
    }
    r.f = a / b;
    if ((r.u & 0x7F800000u) == 0x7F800000u) r.u = (r.u & 0x80000000u) | 0x7F7FFFFFu; /* (an overflow: the largest) */
    return r.f;
}
#endif

/* 2026-12-03 (docs/black-after-scenes.md "Wonderland, 0.0.249"): a value the EE could never make a NaN of (its FPU
 * has none), kept at the old value when the port's IEEE arithmetic makes one; id counts which store did
 * (kh1_nan_kept, the watchdog's nanwatch line).  The field camera's yaw (D_00362684) went NaN in Wonderland from finite
 * inputs and took the player's move and the view with it.  PS2 build: the expression */
#ifdef KH1_PS2
#define PlatKeepf(id, old, x) (x)
#else
extern unsigned int kh1_nan_kept[32];
static __inline__ f32 PlatKeepf(int id, f32 old, f32 x) {
    if (x != x) {
        kh1_nan_kept[id & 31]++;
        return old;
    }
    return x;
}
#endif

#endif /* KH1_PLATFORM_MATH_H */
