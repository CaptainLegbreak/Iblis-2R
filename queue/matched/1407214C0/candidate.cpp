// The Debug build's source for this function (Iblis-2R-Debug 0x1418B5330) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "intrin.h"
#include <xmmintrin.h>
#include <stdbool.h>
#include <stddef.h>
namespace dbg_14182FBA0 {
static __forceinline int sub_000000014182FBA0(char* pThis)
{
    return *(int*)(pThis + 16);
}

}
namespace dbg_14182FC60 {
static __forceinline int sub_000000014182FC60(char* pThis)
{
    return *(int*)(pThis + 12);
}

}
namespace dbg_1418302D0 {
static __forceinline long long sub_00000001418302D0(char* pThis)
{
    return *(long long*)(pThis + 0);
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
namespace dbg_1413D5490 {
struct Object_1413D5490;
struct Object_1413D5490
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001413D5490(Object_1413D5490* pArg1)
{
    __m128 nLocal1 = _mm_mul_ps(pArg1->n00, pArg1->n00);
    __m128 nLocal2 = _mm_shuffle_ps(nLocal1, nLocal1, 153);
    nLocal1 = _mm_add_ss(nLocal1, nLocal2);
    nLocal2 = _mm_shuffle_ps(nLocal2, nLocal2, 85);
    nLocal1 = _mm_add_ss(nLocal1, nLocal2);
    nLocal1 = _mm_sqrt_ss(nLocal1);
    return _mm_shuffle_ps(nLocal1, nLocal1, 0);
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
namespace dbg_14046D1B0 {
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

static __forceinline __m128 sub_000000014046D1B0(Object_141110BF0* pArg1, Object_141110BF0_1* pArg2)
{
    return _mm_add_ps(pArg1->n00, pArg2->n00);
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
namespace dbg_1414DD240 {
static __forceinline __m128 bcCross(__m128 a, __m128 b)
{
    __m128 a_yzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b_yzx = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 c = _mm_sub_ps(_mm_mul_ps(a, b_yzx), _mm_mul_ps(a_yzx, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}

}
namespace dbg_1418777B0 {
typedef struct Object_1418777B0 Object_1418777B0;
typedef struct Object_1418777B0_1 Object_1418777B0_1;
typedef struct Object_1418777B0_2 Object_1418777B0_2;
struct Object_1418777B0
{
    char _unk0x00[0x30];
    __m128 n30;                         // 0x30
    __m128 n40;                         // 0x40
    __m128 n50;                         // 0x50
};
struct Object_1418777B0_1
{
    __m128 n00;                         // 0x00
};
struct Object_1418777B0_2
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_000000014046D1B0(void* a0, void* a1) { auto r_ = dbg_14046D1B0::sub_000000014046D1B0((dbg_14046D1B0::Object_141110BF0*)a0, (dbg_14046D1B0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001406EA9F0(void* a0, void* a1) { auto r_ = dbg_1406EA9F0::sub_00000001406EA9F0((dbg_1406EA9F0::Object_141110BB0*)a0, (dbg_1406EA9F0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 bcCross(__m128 a0, __m128 a1) { auto r_ = dbg_1414DD240::bcCross(*(__m128*)&a0, *(__m128*)&a1); return *(__m128*)&r_; }

static __forceinline void* sub_00000001418777B0(Object_1418777B0* pArg1, Object_1418777B0_2* pArg2, Object_1418777B0_1* pArg3)
{
    __m128 nLocal1 = pArg1->n50;
    __m128 nLocal2 = pArg3->n00;
    __m128 nLocal3 = sub_00000001406EA9F0(&nLocal2, &nLocal1);
    __m128 nLocal4 = bcCross(pArg1->n40, nLocal3);
    __m128 nLocal5 = nLocal4;
    __m128 nLocal6 = pArg1->n30;
    pArg2->n00 = sub_000000014046D1B0(&nLocal6, &nLocal5);
    return pArg2;
}

}
namespace dbg_1418679C0 {
struct Object_1418679C0;
struct Object_1418679C0_1;
struct Object_1418679C0
{
    char _unk0x00[0x10];
    __m128 n10;                         // 0x10
    char _unk0x20[0x20];
    __m128 n40;                         // 0x40
    char _unk0x50[0x130];
    float f180;                         // 0x180
    float f184;                         // 0x184
    char _unk0x188[0x29];
    unsigned char n1B1;                 // 0x1B1
};
struct Object_1418679C0_1
{
    __m128 n00;                         // 0x00
};

extern __m128 g_0000000141577E40;   // 0x0000000141577E40
static __forceinline __m128 sub_0000000141110BF0(void* a0, void* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001413D5490(void* a0) { auto r_ = dbg_1413D5490::sub_00000001413D5490((dbg_1413D5490::Object_1413D5490*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline bool dmGT(void* a0, void* a1) { return dbg_141804650::dmGT((dbg_141804650::Object_141804650_1*)a0, (dbg_141804650::Object_141804650*)a1); }
static __forceinline void sub_00000001418777B0(void* a0, void* a1, void* a2) { dbg_1418777B0::sub_00000001418777B0((dbg_1418777B0::Object_1418777B0*)a0, (dbg_1418777B0::Object_1418777B0_2*)a1, (dbg_1418777B0::Object_1418777B0_1*)a2); }

static __forceinline unsigned char sub_00000001418679C0(Object_1418679C0* pArg1, Object_1418679C0_1* pArg2)
{
    if (!pArg1->n1B1)
    {
        return 0;
    }
    __m128 nLocal1 = sub_0000000141123A60(pArg1->f180);
    __m128 nLocal2 = sub_0000000141123A60(pArg1->f184);
    __m128 nLocal3 = pArg1->n10;
    __m128 nLocal4 = nLocal3;
    __m128 nLocal5;
    sub_00000001418777B0(pArg1, &nLocal5, &nLocal4);
    __m128 nLocal6 = pArg1->n40;
    __m128 nLocal7 = nLocal6;
    __m128 nLocal8 = sub_00000001413D5490(&nLocal7);
    __m128 nLocal9 = nLocal8;
    __m128 nLocal10 = nLocal2;
    __m128 nLocal11 = sub_00000001414DCC20(&nLocal10, &nLocal9);
    __m128 nLocal12 = nLocal5;
    __m128 nLocal13 = sub_00000001413D5490(&nLocal12);
    __m128 nLocal14 = nLocal11;
    __m128 nLocal15 = nLocal13;
    __m128 nLocal16 = sub_0000000141110BF0(&nLocal15, &nLocal14);
    __m128 nLocal17 = nLocal16;
    __m128 nLocal18 = pArg2->n00;
    __m128 nLocal19 = sub_00000001414DCC20(&nLocal18, &nLocal17);
    __m128 nLocal20 = g_0000000141577E40;
    __m128 nLocal21 = g_0000000141577E40;
    __m128 nLocal22 = sub_00000001414DCC20(&nLocal21, &nLocal20);
    __m128 nLocal23 = nLocal1;
    __m128 nLocal24 = nLocal22;
    __m128 nLocal25 = sub_00000001414DCC20(&nLocal24, &nLocal23);
    __m128 nLocal26 = nLocal25;
    __m128 nLocal27 = nLocal19;
    unsigned char nLocal28 = (unsigned char)dmGT(&nLocal27, &nLocal26);
    return (unsigned char)nLocal28;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141833380;
struct Object_1418669D0;
struct Object_1418669D0_1;
struct Object_1418679C0;
struct Object_1418679C0_1;
struct Object_1418B5330;
struct Object_1418B5330_1;
struct Object_1418B5330_2;
struct Object_1418B5330_3;
struct Object_1418B5330
{
    Object_1418B5330_1* p00;            // 0x00
    char _unk0x08[0x48];
    __m128 n50;                         // 0x50
    char _unk0x60[0x30];
    void* p90;                          // 0x90
    char _unk0x98[0x28];
    int nC0;                            // 0xC0
    char _unk0xC4[0x14];
    unsigned char nD8;                  // 0xD8
};
struct Object_1418B5330_1
{
    char _unk0x00[0x4F0];
    void* p4F0;                         // 0x4F0
    int n4F8;                           // 0x4F8
    char _unk0x4FC[0xFC];
    unsigned char n5F8;                 // 0x5F8
    char _unk0x5F9[0x1F7];
    unsigned char n7F0;                 // 0x7F0
};
struct Object_1418B5330_2
{
    unsigned char n00;                  // 0x00
    unsigned char _unk0x01;
    unsigned short _unk0x02;
    int _unk0x04;
    void* _unk0x08[55];
};
struct Object_1418B5330_3
{
    int n00;                            // 0x00
    char _unk0x04[0x190];
    int n194;                           // 0x194
    char _unk0x198[0x2];
    unsigned char n19A;                 // 0x19A
    char _unk0x19B[0x11];
    char n1AC;                          // 0x1AC
    char _unk0x1AD[0x1];
    unsigned char n1AE;                 // 0x1AE
    char _unk0x1AF[0x5];
    unsigned char n1B4;                 // 0x1B4
};

static __forceinline int sub_000000014182FBA0(void* a0) { return dbg_14182FBA0::sub_000000014182FBA0((char*)a0); }
static __forceinline int sub_000000014182FC60(void* a0) { return dbg_14182FC60::sub_000000014182FC60((char*)a0); }
static __forceinline void* sub_00000001418302D0(void* a0) { return (void*)(unsigned long long)dbg_1418302D0::sub_00000001418302D0((char*)a0); }
int sub_00000001406F2F60(Object_141833380*, int*);   // 0x00000001406F2F60
// iblis: differs the debug build's source gives it this prototype
struct ObjA_1406F1BC0;
struct ObjB_1406F1BC0;
void sub_00000001406F1BC0(ObjA_1406F1BC0*, ObjB_1406F1BC0*);   // 0x00000001406F1BC0
static __forceinline void Call_sub_00000001406F1BC0(Object_1418669D0* a0, Object_1418669D0_1* a1) { sub_00000001406F1BC0((ObjA_1406F1BC0*)a0, (ObjB_1406F1BC0*)a1); }
static __forceinline unsigned char sub_00000001418679C0(Object_1418679C0* a0, Object_1418679C0_1* a1) { return (unsigned char)dbg_1418679C0::sub_00000001418679C0((dbg_1418679C0::Object_1418679C0*)a0, (dbg_1418679C0::Object_1418679C0_1*)a1); }

// 0x00000001407214C0
void sub_00000001407214C0(Object_1418B5330* pArg1)
{
    if (!pArg1->nD8)
    {
        return;
    }
    void* pLocal1 = sub_00000001418302D0(&pArg1->p00->n5F8);
    int nLocal2 = 0;
    for (; nLocal2 < pArg1->nC0; ++nLocal2)
    {
        Object_1418B5330_3* pLocal3 = (Object_1418B5330_3*)(&((Object_1418B5330_2*)pLocal1)[((int*)pArg1->p90)[nLocal2]].n00);
        if (pLocal3->n1AC == 2)
        {
            continue;
        }
        pLocal3->n1B4 = 0;
        Call_sub_00000001406F1BC0((Object_1418669D0*)pLocal3, (Object_1418669D0_1*)pArg1->p00);
        BC_ASSERT_TEXT(pLocal3->n194 == -1, "body->m_awakeIndex == dm_nullIndex");
        pLocal3->n194 = sub_000000014182FC60(&pArg1->p00->n7F0);
        void* pLocal4 = &pArg1->p00->n7F0;
        sub_00000001406F2F60((Object_141833380*)pLocal4, &pLocal3->n00);
        pLocal3->n1AE = 1;
        if (pLocal3->n1AC)
        {
            continue;
        }
        __m128 nLocal5 = pArg1->n50;
        if (!sub_00000001418679C0((Object_1418679C0*)pLocal3, (Object_1418679C0_1*)(&nLocal5)))
        {
            continue;
        }
        pLocal3->n1B4 = 1;
        pLocal3->n19A = 0;
        BC_ASSERT_TEXT(pArg1->p00->n4F8 < sub_000000014182FBA0(&pArg1->p00->n5F8), "m_world->m_toiBodyCount < m_world->m_bodies.GetCeiling()");
        ((int*)pArg1->p00->p4F0)[pArg1->p00->n4F8] = pLocal3->n00;
        ++pArg1->p00->n4F8;
    }
}
