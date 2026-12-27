// The Debug build's source for this function (Iblis-2R-Debug 0x1417DFE90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "intrin.h"
#include <xmmintrin.h>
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
struct Object_1417DFE90;
struct Object_1417DFE90
{
    char _unk0x00[0x80];
    void* p80;                          // 0x80
    void* p88;                          // 0x88
    char _unk0x90[0x5E];
    short nEE;                          // 0xEE
    char _unk0xF0[0x18];
    void* p108;                         // 0x108
};

static __forceinline __m128 sub_0000000141110BB0(void* a0, void* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BF0(void* a0, void* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline void sub_0000000141801700(void* a0, void* a1) { dbg_141801700::sub_0000000141801700((dbg_141801700::Object_141801700*)a0, (dbg_141801700::Object_141801700_1*)a1); }

// 0x00000001407083B0
void sub_00000001407083B0(Object_1417DFE90* pArg1, float fArg2)
{
    __m128 nLocal1 = sub_0000000141123A60(fArg2);
    __m128 nLocal2 = sub_0000000141123A60(0.333333343f);
    int nLocal3 = 0;
    for (; nLocal3 < pArg1->nEE; ++nLocal3)
    {
        void* pLocal4 = (short*)pArg1->p80 + (nLocal3 * 3);
        void* pLocal5 = (int*)pArg1->p88 + (nLocal3 * 3);
        short nLocal6 = (short)((unsigned short*)pLocal4)[0];
        short nLocal7 = (short)((unsigned short*)pLocal4)[1];
        short nLocal8 = (short)((unsigned short*)pLocal4)[2];
        __m128 nLocal9 = ((__m128*)pArg1->p108)[(long long)nLocal6];
        __m128 nLocal10 = ((__m128*)pArg1->p108)[(long long)nLocal7];
        __m128 nLocal11 = ((__m128*)pArg1->p108)[(long long)nLocal8];
        __m128 nLocal12 = nLocal11;
        __m128 nLocal13 = nLocal10;
        __m128 nLocal14 = nLocal9;
        __m128 nLocal15 = sub_0000000141110BF0(&nLocal14, &nLocal13);
        __m128 nLocal16 = nLocal15;
        __m128 nLocal17 = nLocal12;
        __m128 nLocal18 = nLocal16;
        __m128 nLocal19 = sub_0000000141110BF0(&nLocal18, &nLocal17);
        __m128 nLocal20 = nLocal19;
        __m128 nLocal21 = nLocal2;
        __m128 nLocal22 = sub_00000001414DCC20(&nLocal21, &nLocal20);
        __m128 nLocal23 = nLocal22;
        __m128 nLocal24 = nLocal11;
        __m128 nLocal25 = sub_0000000141110BB0(&nLocal24, &nLocal23);
        __m128 nLocal26 = nLocal25;
        __m128 nLocal27 = nLocal1;
        __m128 nLocal28 = sub_00000001414DCC20(&nLocal27, &nLocal26);
        __m128 nLocal29 = sub_0000000141123A60(((float*)pLocal5)[0]);
        __m128 nLocal30 = sub_0000000141123A60(((float*)pLocal5)[1]);
        __m128 nLocal31 = sub_0000000141123A60(((float*)pLocal5)[2]);
        __m128 nLocal32 = nLocal28;
        __m128 nLocal33 = nLocal29;
        __m128 nLocal34 = sub_00000001414DCC20(&nLocal33, &nLocal32);
        __m128 nLocal35 = nLocal28;
        __m128 nLocal36 = nLocal30;
        __m128 nLocal37 = sub_00000001414DCC20(&nLocal36, &nLocal35);
        __m128 nLocal38 = nLocal28;
        __m128 nLocal39 = nLocal31;
        __m128 nLocal40 = sub_00000001414DCC20(&nLocal39, &nLocal38);
        __m128 nLocal41 = nLocal34;
        sub_0000000141801700(&nLocal9, &nLocal41);
        __m128 nLocal42 = nLocal37;
        sub_0000000141801700(&nLocal10, &nLocal42);
        __m128 nLocal43 = nLocal40;
        sub_0000000141801700(&nLocal11, &nLocal43);
        ((__m128*)pArg1->p108)[(long long)nLocal6] = nLocal9;
        ((__m128*)pArg1->p108)[(long long)nLocal7] = nLocal10;
        ((__m128*)pArg1->p108)[(long long)nLocal8] = nLocal11;
    }
}
