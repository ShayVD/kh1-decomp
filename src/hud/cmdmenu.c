/* The command menu (docs/modules.md "Session 46"), default flags part.
 * func_0023a968 is the menu's draw hook (func_0023b570 registers it with
 * func_0011ef10): it moves the menu's slide (D_00449908.f7c by f80 times
 * D_002BBDFC, the frame step, unless D_002C5960 bit 0, the pause, is set), picks the menu's
 * sprite set from D_002C5958 bit 0 (func_0023a8d0), fades the entries
 * (func_0023a7e8) and draws each open list of D_002E3170 (the top list at
 * 16, 260, the sub lists beside their parent, no lower than y 348; kind 5,
 * the frame of func_0023a608, at 16, 282), keeping each list's position, size
 * and cursor in D_00449908.  "Command menu" is a guess from the layout; not
 * proved by a boot. */
#include "common.h"
#include "data/data_0042.h"
#include "data/pieces/D_00449908.h"
#include "data/pieces/D_002E3170.h"
#include "data/pieces/D_002C5960.h"
#include "data/pieces/D_002BBDFC.h"
extern s32 D_002C5958;
void func_0024ae00(void *);
void func_0024af00(void *);
typedef Q8_2e3170 It17;
#include "data/types/text_00230000_s11_w19.h"
extern f32 D_002BBDFC;
extern Ob17 D_00650120[];
/* D_00650120[i]: two sprite sets at 0x40 / 0x100 and the one in use. */
typedef struct { u8 pad[0x40]; u8 s0[0xc0]; u8 s1[0xc0]; void *cur; s32 alt; u8 pad1c8[8]; } Menu17;
void func_0023a8d0(Menu17 *);
void func_0023a7e8(void);
void func_0023a720(void);
void func_0023a318(s32, It17 *, s32, s32, Ob17 *, s32, s32, f32);
void func_0023a608(s32, It17 *, s32, s32, f32);
#include "data/bss_0065_typed.h"

void func_0023a8d0(Menu17 *m) {
    s32 chg = 0;
    if (D_002C5958 & 1) {
        if (m->cur != m->s0) {
            m->cur = m->s0;
            func_0024ae00(m->s0);
            chg = 1;
            m->alt = 0;
        }
    } else if (m->cur != m->s1) {
        m->cur = m->s1;
        func_0024ae00(m->s1);
        chg = 1;
        m->alt = 1;
    }
    if (chg) return;
    func_0024af00(m->cur);
}

/* func_0023a968 matches only with func_0023a720 (cmdmenu.nofill.c) above it. */
CONTEXT_ONLY void func_0023a720(void) {
    It17 **pp;
    It17 *p;
    s32 i;
    for (pp = D_002E3170; *pp != 0; pp++) {
        p = *pp;
        if (pp[1] == 0) {
            for (i = 0; i < p->n; i++) {
                if (p->f4 & (1 << i)) p->bright[i] = 0x73;
                else p->bright[i] = 0xE6;
            }
        } else {
            for (i = 0; i < p->n; i++) p->bright[i] = 0x73;
        }
    }
}

#ifndef KH1_PS2
extern int kh1_trictx;
void kh1_tri_banner(f32 fade); /* (host/port/tribanner.c: the triangle's context action above the menu) */
#endif
s32 func_0023a968(void) {
    It17 **list;
    It17 *o;
    s32 chg, k, x, y, h, t, last, last2;
    f32 v;
    k = -1;
    if (D_00449908.f80 != 0.0f) {
        if (!((*(u32 *)&D_002C5960) & 1)) D_00449908.f7c += D_00449908.f80 * D_002BBDFC;
        v = D_00449908.f7c;
        if (v <= 0.0f) {
            D_00449908.f80 = D_00449908.f7c = 0.0f;
        } else if (1.0f <= v) {
            D_00449908.f7c = 1.0f;
            D_00449908.f80 = 0.0f;
        }
    }
    chg = 0;
    func_0023a8d0((Menu17 *)&D_00650120[0]);
    func_0023a7e8();
    list = D_002E3170;
    o = *list;
    if (o) do {
        if (list[1] == 0 && o->f0 != D_00449908.cur) {
            func_0023a720();
            if (D_00449908.cur < o->f0) {
                D_00449908.t[o->f0] = -1;
                chg = 1;
            }
            D_00449908.cur = o->f0;
        }
        last = list[1] == 0;
        switch (o->f0) {
        case 0:
            func_0023a318(0, o, last, chg, &D_00650120[0], 16, 260, D_00449908.f7c);
            D_00449908.a[0] = o->fc;
            D_00449908.p[0 * 2] = 16;
            D_00449908.p[0 * 2 + 1] = 260;
            D_00449908.b[0] = o->n;
            break;
        case 1:
            x = D_00449908.p[0 * 2] + 11;
            if (o->n < 3) y = D_00449908.p[0 * 2 + 1] + 22;
            else y = 348 - o->n * 22;
            func_0023a318(1, o, last, chg, &D_00650120[1], x, y, D_00449908.f7c);
            D_00449908.a[1] = o->fc;
            D_00449908.p[1 * 2] = x;
            D_00449908.p[1 * 2 + 1] = y;
            D_00449908.b[1] = o->n;
            break;
        case 2:
            x = D_00449908.p[0 * 2] + 11;
            if (o->n < 2) y = D_00449908.p[0 * 2 + 1] + 44;
            else y = 348 - o->n * 22;
            func_0023a318(2, o, last, chg, &D_00650120[2], x, y, D_00449908.f7c);
            D_00449908.a[2] = o->fc;
            D_00449908.p[2 * 2] = x;
            D_00449908.p[2 * 2 + 1] = y;
            D_00449908.b[2] = o->n;
            break;
        case 3:
#ifndef KH1_PS2
            if (kh1_trictx && list != D_002E3170 && list[-1]->f0 == 0) { /* (trictx: the summons from the 4th entry) */
                h = o->n * 22; t = D_00449908.a[0] * 22; x = D_00449908.p[0 * 2] + 11; last2 = D_00449908.p[0 * 2 + 1] + h + t + 20; if (last2 >= 369) y = 348 - h; else y = D_00449908.p[0 * 2 + 1] + t;
            } else
#endif
            { h = o->n * 22; t = D_00449908.a[1] * 22; x = D_00449908.p[1 * 2] + 11; last2 = D_00449908.p[1 * 2 + 1] + h + t + 20; if (last2 >= 369) y = 348 - h; else y = D_00449908.p[1 * 2 + 1] + t; }
            func_0023a318(3, o, last, chg, &D_00650120[3], x, y, D_00449908.f7c);
            D_00449908.a[3] = o->fc;
            D_00449908.p[3 * 2] = x;
            D_00449908.p[3 * 2 + 1] = y;
            D_00449908.b[3] = o->n;
            break;
        case 4:
            if (list[-1]->f0 == 1) k = 1;
            else if (list[-1]->f0 == 2) k = 2;
            else if (list[-1]->f0 == 5) k = 5;
            if (k != 5) {
                { s32 py; x = D_00449908.p[k * 2] + 11; h = o->n * 22; py = D_00449908.p[k * 2 + 1]; t = D_00449908.a[k] * 22; last2 = py + h + t + 20; if (last2 >= 369) y = 348 - h; else y = py + t; }
            } else {
                x = D_00449908.p[5 * 2];
                y = 348 - o->n * 22;
            }
            if (k != 2) func_0023a318(4, o, last, chg, &D_00650120[4], x, y, D_00449908.f7c);
            else func_0023a318(4, o, last, chg, &D_00650120[6], x, y, D_00449908.f7c);
            D_00449908.a[4] = o->fc;
            D_00449908.p[4 * 2] = x;
            D_00449908.p[4 * 2 + 1] = y;
            D_00449908.b[4] = o->n;
            break;
        case 5:
            x = 16;
            y = 282;
            func_0023a608(0, o, x, y, D_00449908.f7c);
            D_00449908.a[5] = -1;
            D_00449908.p[5 * 2] = x;
            D_00449908.p[5 * 2 + 1] = y;
            D_00449908.b[5] = o->n;
            break;
        }
        list++;
        { It17 *n = *list; o = n; if (!n) break; }
    } while (1);
#ifndef KH1_PS2
    if (kh1_trictx) kh1_tri_banner(D_00449908.f7c);
#endif
    return 0;
}
