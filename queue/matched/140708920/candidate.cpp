// The Debug build's source for this function (Iblis-2R-Debug 0x1417EDAC0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <xmmintrin.h>
#include "intrin.h"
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
namespace dbg_1406EA8B0 {
struct Object_1406EA8B0;
struct Object_1406EA8B0
{
    __m128 n00;                         // 0x00
};

static __forceinline float bcGetX(Object_1406EA8B0* pArg1)
{
    float fLocal1;
    _mm_store_ss(&fLocal1, pArg1->n00);
    return fLocal1;
}

}
namespace dbg_1414E7350 {
struct Object_1414E7350;
struct Object_1414E7350
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcDot3(void* a0, void* a1) { auto r_ = dbg_1406EA7D0::bcDot3(*(__m128*)a0, *(__m128*)a1); return *(__m128*)&r_; }
static __forceinline float bcGetX(void* a0) { return dbg_1406EA8B0::bcGetX((dbg_1406EA8B0::Object_1406EA8B0*)a0); }

static __forceinline bool bcIsZeroSafe3(Object_1414E7350* pArg1)
{
    __m128 nLocal1 = pArg1->n00;
    __m128 nLocal2 = pArg1->n00;
    __m128 nLocal3 = bcDot3(&nLocal2, &nLocal1);
    __m128 nLocal4 = nLocal3;
    return bcGetX(&nLocal4) > 1.17549435e-35f;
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
namespace dbg_141805E40 {
struct Object_141805E40;
struct Object_141805E40_1;
struct Object_141805E40
{
    __m128 n00;                         // 0x00
};
struct Object_141805E40_1
{
    __m128 n00;                         // 0x00
};

// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static __m128 g_0000000145FECBD0;

static __forceinline __m128 sub_0000000141805E40(Object_141805E40_1* pArg1, Object_141805E40* pArg2)
{
    __m128 nLocal1 = g_0000000145FECBD0;
    __m128 nLocal2 = _mm_rsqrt_ps(pArg2->n00);
    __m128 nLocal3 = _mm_mul_ps(nLocal1, pArg2->n00);
    __m128 nLocal4 = _mm_mul_ps(nLocal2, nLocal2);
    nLocal4 = _mm_mul_ps(nLocal3, nLocal4);
    nLocal4 = _mm_sub_ps(nLocal1, nLocal4);
    nLocal4 = _mm_mul_ps(nLocal2, nLocal4);
    nLocal4 = _mm_add_ps(nLocal2, nLocal4);
    nLocal4 = _mm_mul_ps(nLocal4, pArg1->n00);
    return nLocal4;
}

}
struct Object_141110BB0;
struct Object_141110BB0_1;
struct Object_141110BF0;
struct Object_141110BF0_1;
struct Object_1414E7350;
struct Object_1417EDAC0;
struct Object_1417EDAC0
{
    char _unk0x00[0x30];
    void* p30;                          // 0x30
    char _unk0x38[0x8];
    void* p40;                          // 0x40
    char _unk0x48[0x94];
    short nDC;                          // 0xDC
    char _unk0xDE[0x4];
    short nE2;                          // 0xE2
    char _unk0xE4[0x24];
    void* p108;                         // 0x108
};

static __forceinline __m128 bcDot3(void* a0, void* a1) { auto r_ = dbg_1406EA7D0::bcDot3(*(__m128*)a0, *(__m128*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BB0(Object_141110BB0* a0, Object_141110BB0_1* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BF0(Object_141110BF0* a0, Object_141110BF0_1* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline bool bcIsZeroSafe3(Object_1414E7350* a0) { return dbg_1414E7350::bcIsZeroSafe3((dbg_1414E7350::Object_1414E7350*)a0); }
static __forceinline bool dmGT(void* a0, void* a1) { return dbg_141804650::dmGT((dbg_141804650::Object_141804650_1*)a0, (dbg_141804650::Object_141804650*)a1); }
static __forceinline __m128 sub_0000000141805E40(void* a0, void* a1) { auto r_ = dbg_141805E40::sub_0000000141805E40((dbg_141805E40::Object_141805E40_1*)a0, (dbg_141805E40::Object_141805E40*)a1); return *(__m128*)&r_; }

// 0x0000000140708920
void sub_0000000140708920(Object_1417EDAC0* pArg1, float fArg2)
{
    if (1.1920929e-07f > fArg2)
    {
        return;
    }
    __m128 nLocal1 = sub_0000000141123A60(fArg2);
    int nLocal2 = pArg1->nE2;
    for (; nLocal2 < pArg1->nDC; ++nLocal2)
    {
        short nLocal3 = (short)((unsigned short*)pArg1->p40)[nLocal2];
        if (nLocal3 == -1)
        {
            continue;
        }
        __m128 nLocal4 = sub_0000000141123A60(((float*)pArg1->p30)[nLocal2]);
        __m128 nLocal5 = ((__m128*)pArg1->p108)[nLocal2];
        __m128 nLocal6 = ((__m128*)pArg1->p108)[(long long)nLocal3];
        __m128 nLocal7 = nLocal6;
        __m128 nLocal8 = nLocal5;
        __m128 nLocal9 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal8), (Object_141110BB0_1*)(&nLocal7));
        __m128 nLocal10 = nLocal9;
        __m128 nLocal11 = nLocal9;
        __m128 nLocal12 = bcDot3(&nLocal11, &nLocal10);
        __m128 nLocal13 = nLocal9;
        if (bcIsZeroSafe3((Object_1414E7350*)(&nLocal13)))
        {
            __m128 nLocal14 = nLocal4;
            __m128 nLocal15 = nLocal4;
            __m128 nLocal16 = sub_00000001414DCC20(&nLocal15, &nLocal14);
            __m128 nLocal17 = nLocal16;
            __m128 nLocal18 = nLocal12;
            if (dmGT(&nLocal18, &nLocal17))
            {
                __m128 nLocal19 = nLocal12;
                __m128 nLocal20 = nLocal9;
                __m128 nLocal21 = sub_0000000141805E40(&nLocal20, &nLocal19);
                nLocal9 = nLocal21;
                __m128 nLocal22 = nLocal9;
                __m128 nLocal23 = nLocal4;
                __m128 nLocal24 = sub_00000001414DCC20(&nLocal23, &nLocal22);
                __m128 nLocal25 = nLocal24;
                __m128 nLocal26 = nLocal6;
                __m128 nLocal27 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal26), (Object_141110BF0_1*)(&nLocal25));
                __m128 nLocal28 = nLocal5;
                __m128 nLocal29 = nLocal27;
                __m128 nLocal30 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal29), (Object_141110BB0_1*)(&nLocal28));
                __m128 nLocal31 = nLocal30;
                __m128 nLocal32 = nLocal1;
                __m128 nLocal33 = sub_00000001414DCC20(&nLocal32, &nLocal31);
                __m128 nLocal34 = nLocal33;
                __m128 nLocal35 = nLocal5;
                __m128 nLocal36 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal35), (Object_141110BF0_1*)(&nLocal34));
                ((__m128*)pArg1->p108)[nLocal2] = nLocal36;
            }
        }
    }
}
