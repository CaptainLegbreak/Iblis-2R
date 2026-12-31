// The Debug build's source for this function (Iblis-2R-Debug 0x1417DBF80) with the calls the Release build inlines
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
namespace dbg_141123A60 {
static __forceinline __m128 sub_0000000141123A60(float fArg1)
{
    return _mm_set1_ps(fArg1);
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
namespace dbg_1418004F0 {
struct Object_1418004F0;
struct Object_1418004F0_1;
struct Object_1418004F0
{
    __m128 n00;                         // 0x00
};
struct Object_1418004F0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcSplat(Object_1418004F0* pArg1, Object_1418004F0_1* pArg2)
{
    return _mm_div_ps(pArg1->n00, pArg2->n00);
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
namespace dbg_141803290 {
static __forceinline bool sub_0000000141803290(float fArg1)
{
    float fLocal1 = fArg1;
    return (*(int*)&fLocal1 & 0x7F800000) != 0x7F800000;
}

}
namespace dbg_1418044A0 {
struct Object_1418044A0;
struct Object_1418044A0
{
    __m128 n00;                         // 0x00
};

// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static __m128 g_0000000145FECBE0;
static __forceinline __m128 bcDot3(__m128 a0, __m128 a1) { auto r_ = dbg_1406EA7D0::bcDot3(*(__m128*)&a0, *(__m128*)&a1); return *(__m128*)&r_; }

static __forceinline __m128 sub_00000001418044A0(Object_1418044A0* pArg1)
{
    __m128 nLocal1 = bcDot3(pArg1->n00, pArg1->n00);
    __m128 nLocal2 = _mm_rsqrt_ps(_mm_add_ps(nLocal1, g_0000000145FECBE0));
    __m128 nLocal3 = _mm_mul_ps(pArg1->n00, nLocal2);
    return nLocal3;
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
namespace dbg_1406EA9F0 {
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

static __forceinline __m128 sub_00000001406EA9F0(Object_141110BB0* pArg1, Object_141110BB0_1* pArg2)
{
    return _mm_sub_ps(pArg1->n00, pArg2->n00);
}

}
namespace dbg_141123870 {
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

static __forceinline __m128 sub_0000000141123870(Object_141123870* pArg1, Object_141123870_1* pArg2)
{
    return _mm_mul_ps(pArg1->n00, pArg2->n00);
}

}
namespace dbg_1414DD690 {
typedef struct Object_1414DD690 Object_1414DD690;
struct Object_1414DD690
{
    __m128 n00;                         // 0x00
};

extern __m128 g_00000001417384C0;   // 0x00000001417384C0

static __forceinline __m128 sub_00000001414DD690(Object_1414DD690* pArg1)
{
    __m128 nLocal1 = g_00000001417384C0;
    __m128 nLocal2 = _mm_div_ps(nLocal1, pArg1->n00);
    return nLocal2;
}

}
namespace dbg_1414DD240 {
static __forceinline __m128 bcCross(__m128 a, __m128 b)
{
    __m128 a_yzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b_yzx = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 c = _mm_sub_ps(_mm_mul_ps(a, b_yzx), _mm_mul_ps(a_yzx, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}

}
namespace dbg_141802B10 {
typedef struct Object_141802B10 Object_141802B10;
typedef struct Object_141802B10_1 Object_141802B10_1;
struct Object_141802B10
{
    __m128 n00;                         // 0x00
};
struct Object_141802B10_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcCross(__m128 a0, __m128 a1) { auto r_ = dbg_1414DD240::bcCross(*(__m128*)&a0, *(__m128*)&a1); return *(__m128*)&r_; }

static __forceinline __m128 sub_0000000141802B10(Object_141802B10_1* pArg1, Object_141802B10* pArg2)
{
    __m128 nLocal1 = bcCross(pArg2->n00, pArg1->n00);
    __m128 nLocal2 = _mm_shuffle_ps(pArg1->n00, pArg1->n00, 255);
    __m128 nLocal3 = nLocal2;
    __m128 nLocal4 = _mm_mul_ps(nLocal3, pArg2->n00);
    __m128 nLocal5 = _mm_add_ps(nLocal1, nLocal4);
    nLocal1 = nLocal5;
    __m128 nLocal6 = bcCross(nLocal1, pArg1->n00);
    nLocal1 = nLocal6;
    __m128 nLocal7 = _mm_add_ps(nLocal1, nLocal1);
    __m128 nLocal8 = _mm_add_ps(pArg2->n00, nLocal7);
    nLocal1 = nLocal8;
    return nLocal1;
}

}
namespace dbg_141804730 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141123870;
struct Object_141123870_1;
struct Object_141804BE0;
struct Object_141804730;
struct Object_141804730_1;
struct Object_141804730
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
    __m128 n20;                         // 0x20
};
struct Object_141804730_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001406EA9F0(void* a0, void* a1) { auto r_ = dbg_1406EA9F0::sub_00000001406EA9F0((dbg_1406EA9F0::Object_141110BB0*)a0, (dbg_1406EA9F0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123870(Object_141123870* a0, Object_141123870_1* a1) { auto r_ = dbg_141123870::sub_0000000141123870((dbg_141123870::Object_141123870*)a0, (dbg_141123870::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DD690(void* a0) { auto r_ = dbg_1414DD690::sub_00000001414DD690((dbg_1414DD690::Object_1414DD690*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141802B10(void* a0, void* a1) { auto r_ = dbg_141802B10::sub_0000000141802B10((dbg_141802B10::Object_141802B10_1*)a0, (dbg_141802B10::Object_141802B10*)a1); return *(__m128*)&r_; }

static __forceinline __m128 sub_0000000141804730(Object_141804730* pArg1, Object_141804730_1* pArg2)
{
    __m128 nLocal1 = pArg1->n20;
    BC_ASSERT_TEXT(dmIsUniform((Object_141804BE0*)(&nLocal1)), "dmIsUniform(xf.s)");
    __m128 nLocal2 = pArg1->n20;
    __m128 nLocal3 = sub_00000001414DD690(&nLocal2);
    __m128 nLocal4 = pArg1->n00;
    __m128 nLocal5 = pArg2->n00;
    __m128 nLocal6 = sub_00000001406EA9F0(&nLocal5, &nLocal4);
    __m128 nLocal7 = nLocal6;
    __m128 nLocal8 = pArg1->n10;
    __m128 nLocal9 = sub_0000000141802B10(&nLocal8, &nLocal7);
    __m128 nLocal10 = nLocal9;
    __m128 nLocal11 = nLocal3;
    __m128 nLocal12 = sub_0000000141123870((Object_141123870*)(&nLocal11), (Object_141123870_1*)(&nLocal10));
    return nLocal12;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1418061D0 {
struct Object_1418061D0;
struct Object_1418061D0_1;
struct Object_1418061D0
{
    __m128 n00;                         // 0x00
};
struct Object_1418061D0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001418061D0(Object_1418061D0* pArg1, Object_1418061D0_1* pArg2)
{
    __m128 nLocal1 = _mm_shuffle_ps(pArg1->n00, pArg1->n00, 39);
    nLocal1 = _mm_move_ss(nLocal1, pArg2->n00);
    nLocal1 = _mm_shuffle_ps(nLocal1, nLocal1, 39);
    return nLocal1;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418004F0;
struct Object_1418004F0_1;
struct Object_141801700;
struct Object_141801700_1;
struct Object_1417DBF80;
struct Object_1417DBF80_1;
struct Object_1417DBF80_2;
struct Object_1417DBF80
{
    char _unk0x00[0xD8];
    float fD8;                          // 0xD8
    short nDC;                          // 0xDC
    char _unk0xDE[0x4];
    short nE2;                          // 0xE2
    char _unk0xE4[0x24];
    void* p108;                         // 0x108
    char _unk0x110[0x10];
    void* p120;                         // 0x120
    char _unk0x128[0xA8];
    unsigned char n1D0;                 // 0x1D0
    char _unk0x1D1[0x1F];
    __m128 n1F0;                        // 0x1F0
    char _unk0x200[0xA4];
    float f2A4;                         // 0x2A4
};
struct Object_1417DBF80_1
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
    char _unk0x20[0x10];
    float f30;                          // 0x30
    float f34;                          // 0x34
    char _unk0x38[0x10];
    int n48;                            // 0x48
};
struct Object_1417DBF80_2
{
    long long _unk0x00[2];
};

extern __m128 g_0000000141578140;   // 0x0000000141578140
static __forceinline __m128 bcLenSquared3(void* a0) { auto r_ = dbg_1406EA990::bcLenSquared3((dbg_1406EA990::Object_1406EA990*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BB0(void* a0, void* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 bcSplat(Object_1418004F0* a0, Object_1418004F0_1* a1) { auto r_ = dbg_1418004F0::bcSplat((dbg_1418004F0::Object_1418004F0*)a0, (dbg_1418004F0::Object_1418004F0_1*)a1); return *(__m128*)&r_; }
static __forceinline void* sub_0000000141801700(Object_141801700* a0, Object_141801700_1* a1) { return (void*)dbg_141801700::sub_0000000141801700((dbg_141801700::Object_141801700*)a0, (dbg_141801700::Object_141801700_1*)a1); }
static __forceinline bool bcIsFinite(float a0) { return dbg_141803290::sub_0000000141803290(a0); }
static __forceinline __m128 sub_00000001418044A0(void* a0) { auto r_ = dbg_1418044A0::sub_00000001418044A0((dbg_1418044A0::Object_1418044A0*)a0); return *(__m128*)&r_; }
static __forceinline bool dmGT(void* a0, void* a1) { return dbg_141804650::dmGT((dbg_141804650::Object_141804650_1*)a0, (dbg_141804650::Object_141804650*)a1); }
static __forceinline __m128 sub_0000000141804730(void* a0, void* a1) { auto r_ = dbg_141804730::sub_0000000141804730((dbg_141804730::Object_141804730*)a0, (dbg_141804730::Object_141804730_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001418061D0(void* a0, void* a1) { auto r_ = dbg_1418061D0::sub_00000001418061D0((dbg_1418061D0::Object_1418061D0*)a0, (dbg_1418061D0::Object_1418061D0_1*)a1); return *(__m128*)&r_; }

// 0x0000000140706C10
void sub_0000000140706C10(Object_1417DBF80* pArg1, Object_1417DBF80_1* pArg2)
{
    if (pArg1->f2A4 == 0.0f)
    {
        return;
    }
    if (!bcIsFinite(pArg2->f30))
    {
        BC_ASSERT_TEXT(bcIsFinite(pArg2->f30), "bcIsFinite(explosion.m_magnitude)");
        return;
    }
    if (!bcIsFinite(pArg1->f2A4))
    {
        BC_ASSERT_TEXT(bcIsFinite(pArg1->f2A4), "bcIsFinite(m_tuning.explosionFactor)");
        return;
    }
    int nLocal1 = pArg2->n48;
    __m128 nLocal2 = g_0000000141578140;
    __m128 nLocal3 = pArg2->n00;
    __m128 nLocal4 = sub_00000001418061D0(&nLocal3, &nLocal2);
    __m128 nLocal5 = sub_0000000141123A60(pArg1->f2A4 * pArg2->f30 / pArg1->fD8);
    __m128 nLocal6 = pArg2->n10;
    __m128 nLocal7 = sub_0000000141804730(&pArg1->n1D0, &nLocal6);
    __m128 nLocal8 = pArg1->n1F0;
    __m128 nLocal9 = sub_0000000141123A60(pArg2->f34);
    __m128 nLocal10 = nLocal9;
    __m128 nLocal11 = nLocal8;
    __m128 nLocal12 = nLocal10;
    __m128 nLocal13 = bcSplat((Object_1418004F0*)(&nLocal12), (Object_1418004F0_1*)(&nLocal11));
    __m128 nLocal14 = nLocal13;
    __m128 nLocal15 = nLocal13;
    __m128 nLocal16 = sub_00000001414DCC20(&nLocal15, &nLocal14);
    int nLocal17 = pArg1->nE2;
    for (; nLocal17 < pArg1->nDC; ++nLocal17)
    {
        __m128 nLocal18 = nLocal7;
        __m128 nLocal19 = ((__m128*)pArg1->p108)[nLocal17];
        __m128 nLocal20 = sub_0000000141110BB0(&nLocal19, &nLocal18);
        __m128 nLocal21 = nLocal20;
        __m128 nLocal22 = bcLenSquared3(&nLocal21);
        __m128 nLocal23 = nLocal16;
        __m128 nLocal24 = nLocal22;
        if (dmGT(&nLocal24, &nLocal23))
        {
            continue;
        }
        if (nLocal1 == 2)
        {
            __m128 nLocal25 = nLocal20;
            __m128 nLocal26 = sub_00000001418044A0(&nLocal25);
            nLocal20 = nLocal26;
        }
        else
        {
            nLocal20 = nLocal4;
        }
        __m128 nLocal27 = nLocal20;
        __m128 nLocal28 = nLocal5;
        __m128 nLocal29 = sub_00000001414DCC20(&nLocal28, &nLocal27);
        __m128 nLocal30 = nLocal29;
        sub_0000000141801700((Object_141801700*)((Object_1417DBF80_2*)pArg1->p120 + nLocal17), (Object_141801700_1*)(&nLocal30));
    }
}
