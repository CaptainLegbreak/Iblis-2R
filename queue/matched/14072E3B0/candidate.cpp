// The Debug build's source for this function (Iblis-2R-Debug 0x14190D950) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <xmmintrin.h>
#include "intrin.h"
#include <stdbool.h>
#include <stddef.h>
namespace dbg_1406EA7D0 {
static __forceinline __m128 bcDot3(__m128 v1, __m128 v2)
{
    __m128 vDot = _mm_mul_ps(v1, v2);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(0, 0, 0, 0));
}

}
namespace dbg_1406EA990 {
struct Object_1406EA990;
struct Object_1406EA990
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcDot3(void* a0, void* a1) { auto r_ = dbg_1406EA7D0::bcDot3(*(__m128*)a0, *(__m128*)a1); return *(__m128*)&r_; }

static __forceinline __m128 bcLenSquared3(Object_1406EA990* pArg1)
{
    __m128 nLocal1 = pArg1->n00;
    __m128 nLocal2 = pArg1->n00;
    __m128 nLocal3 = bcDot3(&nLocal2, &nLocal1);
    return nLocal3;
}

}
namespace dbg_141110BB0 {
struct Object_141110BB0;
struct Object_141110BB0_1;
struct Object_141110BB0
{
    __m128 n00;                         // 0x00
};
struct Object_141110BB0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_0000000141110BB0(Object_141110BB0* pArg1, Object_141110BB0_1* pArg2)
{
    return _mm_sub_ps(pArg1->n00, pArg2->n00);
}

}
namespace dbg_141110BF0 {
struct Object_141110BF0;
struct Object_141110BF0_1;
struct Object_141110BF0
{
    __m128 n00;                         // 0x00
};
struct Object_141110BF0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_0000000141110BF0(Object_141110BF0* pArg1, Object_141110BF0_1* pArg2)
{
    return _mm_add_ps(pArg1->n00, pArg2->n00);
}

}
namespace dbg_141123A60 {
static __forceinline __m128 sub_0000000141123A60(float fArg1)
{
    return _mm_set1_ps(fArg1);
}

}
namespace dbg_141450650 {
typedef struct Object_141450650 Object_141450650;
typedef struct Object_141450650_1 Object_141450650_1;
struct Object_141450650
{
    __m128 n00;                         // 0x00
};
struct Object_141450650_1
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
    __m128 n20;                         // 0x20
};

static __forceinline __m128 sub_0000000141450650(Object_141450650_1* pArg1, Object_141450650* pArg2)
{
    __m128 nLocal1 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 0);
    __m128 nLocal2 = nLocal1;
    __m128 nLocal3 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 85);
    __m128 nLocal4 = nLocal3;
    __m128 nLocal5 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 170);
    __m128 nLocal6 = nLocal5;
    __m128 nLocal7 = _mm_mul_ps(pArg1->n00, nLocal2);
    __m128 nLocal8 = nLocal7;
    __m128 nLocal9 = _mm_mul_ps(pArg1->n10, nLocal4);
    __m128 nLocal10 = _mm_add_ps(nLocal9, nLocal8);
    nLocal8 = nLocal10;
    __m128 nLocal11 = _mm_mul_ps(pArg1->n20, nLocal6);
    __m128 nLocal12 = _mm_add_ps(nLocal11, nLocal8);
    nLocal8 = nLocal12;
    return nLocal8;
}

}
namespace dbg_1414DCC20 {
struct Object_141123870;
struct Object_141123870_1;
struct Object_141123870
{
    __m128 n00;                         // 0x00
};
struct Object_141123870_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001414DCC20(Object_141123870* pArg1, Object_141123870_1* pArg2)
{
    return _mm_mul_ps(pArg1->n00, pArg2->n00);
}

}
namespace dbg_1414E73F0 {
static __forceinline __m128 bcNormalize3(void* pArg1)
{
    __m128 t = _mm_mul_ps(*(const __m128*)pArg1, *(const __m128*)pArg1);
    __m128 x = _mm_shuffle_ps(t, t, 0x99);
    t = _mm_add_ss(t, x);
    x = _mm_shuffle_ps(x, x, 0x55);
    t = _mm_add_ss(t, x);
    t = _mm_div_ss(_mm_set_ss(1.0f), _mm_sqrt_ss(t));
    t = _mm_shuffle_ps(t, t, 0);
    return _mm_mul_ps(t, *(const __m128*)pArg1);
}

}
namespace dbg_141801700 {
struct Object_141801700;
struct Object_141801700_1;
struct Object_141801700
{
    __m128 n00;                         // 0x00
};
struct Object_141801700_1
{
    __m128 n00;                         // 0x00
};

static __forceinline void* sub_0000000141801700(Object_141801700* pArg1, Object_141801700_1* pArg2)
{
    pArg1->n00 = _mm_add_ps(pArg1->n00, pArg2->n00);
    return pArg1;
}

}
namespace dbg_141804650 {
struct Object_141804650;
struct Object_141804650_1;
struct Object_141804650
{
    __m128 n00;                         // 0x00
};
struct Object_141804650_1
{
    __m128 n00;                         // 0x00
};

static __forceinline bool dmGT(Object_141804650_1* pArg1, Object_141804650* pArg2)
{
    __m128 nLocal2 = _mm_cmplt_ps(pArg2->n00, pArg1->n00);
    return _mm_movemask_ps(nLocal2) == 15;
}

}
struct Object_141801700;
struct Object_141801700_1;
struct Object_14190D950;
struct Object_14190D950_1;
struct Object_14190D950_2;
struct Object_14190D950_3;
struct Object_14190D950
{
    char _unk0x00[0x94];
    float f94;                          // 0x94
    char _unk0x98[0x34];
    int nCC;                            // 0xCC
};
struct Object_14190D950_1
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
};
struct Object_14190D950_2
{
    __m128 n00;                         // 0x00
    char _unk0x10[0x38];
    void* p48;                          // 0x48
};
struct Object_14190D950_3
{
    char _unk0x00[0x30];
    __m128 n30;                         // 0x30
    unsigned char n40;                  // 0x40
    char _unk0x41[0x3F];
    unsigned char n80;                  // 0x80
    char _unk0x81[0x3F];
    unsigned char nC0;                  // 0xC0
    char _unk0xC1[0x3F];
    __m128 n100;                        // 0x100
    float f110;                         // 0x110
    float f114;                         // 0x114
};

static __forceinline __m128 bcLenSquared3(void* a0) { auto r_ = dbg_1406EA990::bcLenSquared3((dbg_1406EA990::Object_1406EA990*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BB0(void* a0, void* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BF0(void* a0, void* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141450650(void* a0, void* a1) { auto r_ = dbg_141450650::sub_0000000141450650((dbg_141450650::Object_141450650_1*)a0, (dbg_141450650::Object_141450650*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 bcNormalize3(void* a0) { auto r_ = dbg_1414E73F0::bcNormalize3((void*)a0); return *(__m128*)&r_; }
static __forceinline void* sub_0000000141801700(Object_141801700* a0, Object_141801700_1* a1) { return (void*)dbg_141801700::sub_0000000141801700((dbg_141801700::Object_141801700*)a0, (dbg_141801700::Object_141801700_1*)a1); }
static __forceinline bool dmGT(void* a0, void* a1) { return dbg_141804650::dmGT((dbg_141804650::Object_141804650_1*)a0, (dbg_141804650::Object_141804650*)a1); }

// 0x000000014072E3B0
void sub_000000014072E3B0(Object_14190D950_3* pArg1, Object_14190D950_2* pArg2, Object_14190D950* pArg3)
{
    int nLocal1 = pArg3->nCC;
    __m128 nLocal2 = ((Object_14190D950_1*)pArg2->p48)[nLocal1].n00;
    __m128 nLocal3 = ((Object_14190D950_1*)pArg2->p48)[nLocal1].n10;
    __m128 nLocal4 = nLocal3;
    __m128 nLocal5 = sub_0000000141450650(&pArg1->n40, &nLocal4);
    __m128 nLocal6 = nLocal5;
    __m128 nLocal7 = nLocal2;
    __m128 nLocal8 = sub_0000000141110BF0(&nLocal7, &nLocal6);
    __m128 nLocal9 = pArg1->n30;
    __m128 nLocal10 = sub_0000000141123A60(pArg1->f110);
    __m128 nLocal11 = nLocal10;
    __m128 nLocal12 = nLocal9;
    __m128 nLocal13 = nLocal11;
    __m128 nLocal14 = sub_00000001414DCC20(&nLocal13, &nLocal12);
    __m128 nLocal15 = nLocal8;
    __m128 nLocal16 = pArg1->n100;
    __m128 nLocal17 = sub_0000000141110BB0(&nLocal16, &nLocal15);
    __m128 nLocal18 = nLocal14;
    __m128 nLocal19 = nLocal17;
    __m128 nLocal20 = sub_0000000141110BB0(&nLocal19, &nLocal18);
    __m128 nLocal21 = nLocal20;
    __m128 nLocal22 = sub_0000000141450650(&pArg1->nC0, &nLocal21);
    __m128 nLocal23 = pArg1->n30;
    __m128 nLocal24 = nLocal22;
    sub_0000000141801700((Object_141801700*)(&pArg1->n30), (Object_141801700_1*)(&nLocal24));
    __m128 nLocal25 = sub_0000000141123A60(pArg1->f114);
    __m128 nLocal26 = nLocal25;
    __m128 nLocal27 = pArg2->n00;
    __m128 nLocal28 = sub_00000001414DCC20(&nLocal27, &nLocal26);
    __m128 nLocal29 = nLocal28;
    __m128 nLocal30 = nLocal28;
    __m128 nLocal31 = sub_00000001414DCC20(&nLocal30, &nLocal29);
    __m128 nLocal32 = pArg1->n30;
    __m128 nLocal33 = bcLenSquared3(&nLocal32);
    __m128 nLocal34 = nLocal31;
    __m128 nLocal35 = nLocal33;
    if (dmGT(&nLocal35, &nLocal34))
    {
        __m128 nLocal36 = pArg1->n30;
        __m128 nLocal37 = bcNormalize3(&nLocal36);
        __m128 nLocal38 = nLocal37;
        __m128 nLocal39 = nLocal28;
        __m128 nLocal40 = sub_00000001414DCC20(&nLocal39, &nLocal38);
        pArg1->n30 = nLocal40;
    }
    __m128 nLocal41 = nLocal23;
    __m128 nLocal42 = pArg1->n30;
    __m128 nLocal43 = sub_0000000141110BB0(&nLocal42, &nLocal41);
    nLocal22 = nLocal43;
    __m128 nLocal44 = sub_0000000141123A60(pArg3->f94);
    __m128 nLocal45 = nLocal22;
    __m128 nLocal46 = nLocal44;
    __m128 nLocal47 = sub_00000001414DCC20(&nLocal46, &nLocal45);
    __m128 nLocal48 = nLocal47;
    sub_0000000141801700((Object_141801700*)(&nLocal2), (Object_141801700_1*)(&nLocal48));
    __m128 nLocal49 = nLocal22;
    __m128 nLocal50 = sub_0000000141450650(&pArg1->n80, &nLocal49);
    __m128 nLocal51 = nLocal50;
    sub_0000000141801700((Object_141801700*)(&nLocal3), (Object_141801700_1*)(&nLocal51));
    ((Object_14190D950_1*)pArg2->p48)[nLocal1].n00 = nLocal2;
    ((Object_14190D950_1*)pArg2->p48)[nLocal1].n10 = nLocal3;
}
