// The Debug build's source for this function (Iblis-2R-Debug 0x14185E050) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <xmmintrin.h>
#include <emmintrin.h>
#include "intrin.h"
namespace dbg_14046D390 {
typedef __declspec(align(1)) __m128 Vector4;     // four floats at any address

static __forceinline void sub_000000014046D390(void* pArg1, void* pArg2)
{
    *(Vector4*)pArg1 = *(Vector4*)pArg2;
}

}
namespace dbg_14046D230 {
typedef __declspec(align(1)) __m128 Vector4;     // four floats at any address

struct Object_14046D230;
struct Object_14046D230_1;
struct Object_14046D230_2;
struct Object_14046D230_2
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
};
struct Object_14046D230_1
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    char _unk0x0C[0x4];
};
struct Object_14046D230
{
    void* _unk0x00[2];
};

static __forceinline void sub_000000014046D390(void* a0, void* a1) { dbg_14046D390::sub_000000014046D390((void*)a0, (void*)a1); }

static __forceinline void* sub_000000014046D230(Object_14046D230_2* pArg1, void* pArg2)
{
    Object_14046D230 tLocal1;
    *(Vector4*)(&tLocal1) = *(Vector4*)pArg2;
    Object_14046D230_1 tLocal2;
    sub_000000014046D390(&tLocal2, &tLocal1);
    Object_14046D230_2 tLocal3;
    tLocal3.f00 = tLocal2.f00;
    tLocal3.f04 = tLocal2.f04;
    tLocal3.f08 = tLocal2.f08;
    *pArg1 = tLocal3;
    return pArg1;
}

}
namespace dbg_14046D2F0 {
struct Vector3_14046D2F0
{
    float x;                            // 0x00
    float y;                            // 0x04
    float z;                            // 0x08
};

static __forceinline __m128 sub_000000014046D2F0(Vector3_14046D2F0 const* pVector)
{
    __m128 tXY = _mm_castpd_ps(_mm_load_sd((double const*)&pVector->x));
    __m128 tZ = _mm_load_ss(&pVector->z);
    return _mm_movelh_ps(tXY, tZ);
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
namespace dbg_1414DD240 {
static __forceinline __m128 bcCross(__m128 a, __m128 b)
{
    __m128 a_yzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b_yzx = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 c = _mm_sub_ps(_mm_mul_ps(a, b_yzx), _mm_mul_ps(a_yzx, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}

}
namespace dbg_1414E7560 {
struct Object_1414E7560;
struct Object_1414E7560
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001414E7560(Object_1414E7560* pArg1)
{
    return _mm_shuffle_ps(pArg1->n00, pArg1->n00, 0);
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
namespace dbg_1418016B0 {
struct Object_1418016B0;
struct Object_1418016B0_1;
struct Object_1418016B0
{
    __m128 n00;                         // 0x00
};
struct Object_1418016B0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline void* sub_00000001418016B0(Object_1418016B0* pArg1, Object_1418016B0_1* pArg2)
{
    pArg1->n00 = _mm_mul_ps(pArg1->n00, pArg2->n00);
    return pArg1;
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
namespace dbg_1418046C0 {
struct Object_1418046C0;
struct Object_1418046C0
{
    __m128 n00;                         // 0x00
};

// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static __m128 g_0000000141577EA0;   // 0x0000000141577EA0

static __forceinline bool dmGTZ(Object_1418046C0* pArg1)
{
    __m128 nLocal2 = _mm_cmplt_ps(g_0000000141577EA0, pArg1->n00);
    return _mm_movemask_ps(nLocal2) == 15;
}

}
namespace dbg_14185D6B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14185D6B0;
struct Object_14185D6B0_1;
struct Object_14185D6B0_1
{
    char _unk0x00[0x3];
    bool b03;                               // 0x03
};
struct Object_14185D6B0
{
    char _unk0x00[0x10];
    Object_14185D6B0_1* p10;                // 0x10
    char _unk0x18[0x1C];
    int n34;                                // 0x34
};

static __forceinline bool sub_000000014185D6B0(Object_14185D6B0* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < pArg1->n34, "0 <= edgeIndex && edgeIndex < polytope->m_subEdgeCount");
    return pArg1->p10[nArg2].b03;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14185D790 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14185D790;
struct Object_14185D790
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
    char _unk0x20[0x10];
    int n30;                            // 0x30
};

static __forceinline unsigned char sub_000000014185D790(Object_14185D790* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < pArg1->n30, "0 <= faceIndex && faceIndex < polytope->m_faceCount");
    return (unsigned char)((unsigned char*)pArg1->p18)[nArg2];
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14185D800 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14185D800;
struct Object_14185D800_1;
struct Object_14185D800_2;
struct Object_14185D800
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    void* p10;                          // 0x10
    char _unk0x18[0x14];
    int n2C;                            // 0x2C
    char _unk0x30[0x4];
    int n34;                            // 0x34
};
struct Object_14185D800_1
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
    char _unk0x02[0x2];
};
struct Object_14185D800_2
{
    int _unk0x00[3];
};

static __forceinline __m128 sub_000000014046D2F0(void* a0) { auto r_ = dbg_14046D2F0::sub_000000014046D2F0((dbg_14046D2F0::Vector3_14046D2F0 const*)a0); return *(__m128*)&r_; }

static __forceinline __m128 sub_000000014185D800(Object_14185D800* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < pArg1->n34, "0 <= edgeIndex && edgeIndex < polytope->m_subEdgeCount");
    int nLocal2 = ((Object_14185D800_1*)pArg1->p10)[nArg2].n01;
    BC_ASSERT_TEXT(nLocal2 < pArg1->n2C, "tail < polytope->m_vertexCount");
    __m128 nLocal1 = sub_000000014046D2F0((Object_14185D800_2*)pArg1->p00 + nLocal2);
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141110BB0;
struct Object_141110BB0_1;
struct Object_141110BF0;
struct Object_141110BF0_1;
struct Object_1414E7560;
struct Object_1418004F0;
struct Object_1418004F0_1;
struct Object_1418016B0;
struct Object_1418016B0_1;
struct Object_141801700;
struct Object_141801700_1;
struct Object_14185D6B0;
struct Object_14185D790;
struct Object_14185D800;
struct Object_14185E050;
struct Object_14185E050_1;
struct Object_14185E050_2;
struct Object_14185E050
{
    void* p00;                          // 0x00
    char _unk0x08[0x18];
    unsigned char n20;                  // 0x20
    char _unk0x21[0xB];
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    char _unk0x34[0x4];
    float f38;                          // 0x38
    float f3C;                          // 0x3C
};
struct Object_14185E050_1
{
    int _unk0x00[3];
};
struct Object_14185E050_2
{
    int _unk0x00[3];
};

// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static __m128 g_0000000145FF3070;
// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static __m128 g_0000000141578010;   // 0x0000000141578010
static __forceinline Object_14185E050_2 sub_000000014046D230(void* a0) { Object_14185E050_2 r_; dbg_14046D230::sub_000000014046D230((dbg_14046D230::Object_14046D230_2*)&r_, (void*)a0); return r_; }
static __forceinline __m128 sub_000000014046D2F0(void* a0) { auto r_ = dbg_14046D2F0::sub_000000014046D2F0((dbg_14046D2F0::Vector3_14046D2F0 const*)a0); return *(__m128*)&r_; }
static __forceinline float bcGetX(void* a0) { return dbg_1406EA8B0::bcGetX((dbg_1406EA8B0::Object_1406EA8B0*)a0); }
static __forceinline __m128 sub_0000000141110BB0(Object_141110BB0* a0, Object_141110BB0_1* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BF0(Object_141110BF0* a0, Object_141110BF0_1* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001413D5490(void* a0) { auto r_ = dbg_1413D5490::sub_00000001413D5490((dbg_1413D5490::Object_1413D5490*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 bcCross(__m128 a0, __m128 a1) { auto r_ = dbg_1414DD240::bcCross(*(__m128*)&a0, *(__m128*)&a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414E7560(Object_1414E7560* a0) { auto r_ = dbg_1414E7560::sub_00000001414E7560((dbg_1414E7560::Object_1414E7560*)a0); return *(__m128*)&r_; }
static __forceinline __m128 bcSplat(Object_1418004F0* a0, Object_1418004F0_1* a1) { auto r_ = dbg_1418004F0::bcSplat((dbg_1418004F0::Object_1418004F0*)a0, (dbg_1418004F0::Object_1418004F0_1*)a1); return *(__m128*)&r_; }
static __forceinline void* sub_00000001418016B0(Object_1418016B0* a0, Object_1418016B0_1* a1) { return (void*)dbg_1418016B0::sub_00000001418016B0((dbg_1418016B0::Object_1418016B0*)a0, (dbg_1418016B0::Object_1418016B0_1*)a1); }
static __forceinline void* sub_0000000141801700(Object_141801700* a0, Object_141801700_1* a1) { return (void*)dbg_141801700::sub_0000000141801700((dbg_141801700::Object_141801700*)a0, (dbg_141801700::Object_141801700_1*)a1); }
static __forceinline bool dmGTZ(void* a0) { return dbg_1418046C0::dmGTZ((dbg_1418046C0::Object_1418046C0*)a0); }
static __forceinline int sub_000000014185D6B0(Object_14185D6B0* a0, int a1) { return (int)dbg_14185D6B0::sub_000000014185D6B0((dbg_14185D6B0::Object_14185D6B0*)a0, a1); }
static __forceinline int sub_000000014185D790(Object_14185D790* a0, int a1) { return (int)dbg_14185D790::sub_000000014185D790((dbg_14185D790::Object_14185D790*)a0, a1); }
static __forceinline __m128 sub_000000014185D800(Object_14185D800* a0, int a1) { auto r_ = dbg_14185D800::sub_000000014185D800((dbg_14185D800::Object_14185D800*)a0, a1); return *(__m128*)&r_; }

// 0x00000001406FEC90
void sub_00000001406FEC90(Object_14185E050* pArg1)
{
    BC_ASSERT_TEXT(pArg1->n2C >= 3 && pArg1->n30 >= 1, "3 <= polytope->m_vertexCount && 1 <= polytope->m_faceCount");
    __m128 nLocal1 = g_0000000145FF3070;
    __m128 nLocal2 = sub_000000014046D2F0(&((Object_14185E050_1*)pArg1->p00)[0]);
    __m128 nLocal3 = g_0000000145FF3070;
    __m128 nLocal4 = g_0000000145FF3070;
    int nLocal5 = 0;
    for (; nLocal5 < pArg1->n30; ++nLocal5)
    {
        int nLocal6 = sub_000000014185D790((Object_14185D790*)pArg1, nLocal5);
        int nLocal7 = nLocal6;
        __m128 nLocal8 = sub_000000014185D800((Object_14185D800*)pArg1, nLocal7);
        __m128 nLocal9 = nLocal2;
        __m128 nLocal10 = nLocal8;
        __m128 nLocal11 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal10), (Object_141110BB0_1*)(&nLocal9));
        nLocal7 = sub_000000014185D6B0((Object_14185D6B0*)pArg1, nLocal7);
        __m128 nLocal12 = sub_000000014185D800((Object_14185D800*)pArg1, nLocal7);
        __m128 nLocal13 = nLocal2;
        __m128 nLocal14 = nLocal12;
        __m128 nLocal15 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal14), (Object_141110BB0_1*)(&nLocal13));
        nLocal7 = sub_000000014185D6B0((Object_14185D6B0*)pArg1, nLocal7);
        do
        {
            __m128 nLocal16 = sub_000000014185D800((Object_14185D800*)pArg1, nLocal7);
            __m128 nLocal17 = nLocal2;
            __m128 nLocal18 = nLocal16;
            __m128 nLocal19 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal18), (Object_141110BB0_1*)(&nLocal17));
            __m128 nLocal20 = nLocal11;
            __m128 nLocal21 = nLocal15;
            __m128 nLocal22 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal21), (Object_141110BB0_1*)(&nLocal20));
            __m128 nLocal23 = nLocal11;
            __m128 nLocal24 = nLocal19;
            __m128 nLocal25 = sub_0000000141110BB0((Object_141110BB0*)(&nLocal24), (Object_141110BB0_1*)(&nLocal23));
            __m128 nLocal26 = bcCross(nLocal22, nLocal25);
            __m128 nLocal27 = nLocal26;
            __m128 nLocal28 = sub_00000001413D5490(&nLocal27);
            __m128 nLocal29 = nLocal28;
            sub_0000000141801700((Object_141801700*)(&nLocal1), (Object_141801700_1*)(&nLocal29));
            __m128 nLocal30 = nLocal15;
            __m128 nLocal31 = nLocal11;
            __m128 nLocal32 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal31), (Object_141110BF0_1*)(&nLocal30));
            __m128 nLocal33 = nLocal19;
            __m128 nLocal34 = nLocal32;
            __m128 nLocal35 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal34), (Object_141110BF0_1*)(&nLocal33));
            __m128 nLocal36 = nLocal35;
            __m128 nLocal37 = nLocal19;
            __m128 nLocal38 = sub_00000001414DCC20(&nLocal37, &nLocal36);
            __m128 nLocal39 = nLocal15;
            __m128 nLocal40 = nLocal11;
            __m128 nLocal41 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal40), (Object_141110BF0_1*)(&nLocal39));
            __m128 nLocal42 = nLocal41;
            __m128 nLocal43 = nLocal15;
            __m128 nLocal44 = sub_00000001414DCC20(&nLocal43, &nLocal42);
            __m128 nLocal45 = nLocal11;
            __m128 nLocal46 = nLocal11;
            __m128 nLocal47 = sub_00000001414DCC20(&nLocal46, &nLocal45);
            __m128 nLocal48 = nLocal44;
            __m128 nLocal49 = nLocal47;
            __m128 nLocal50 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal49), (Object_141110BF0_1*)(&nLocal48));
            __m128 nLocal51 = nLocal38;
            __m128 nLocal52 = nLocal50;
            __m128 nLocal53 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal52), (Object_141110BF0_1*)(&nLocal51));
            __m128 nLocal54 = nLocal35;
            __m128 nLocal55 = sub_00000001414E7560((Object_1414E7560*)(&nLocal54));
            __m128 nLocal56 = nLocal26;
            __m128 nLocal57 = sub_00000001414E7560((Object_1414E7560*)(&nLocal56));
            __m128 nLocal58 = nLocal55;
            __m128 nLocal59 = nLocal57;
            __m128 nLocal60 = sub_00000001414DCC20(&nLocal59, &nLocal58);
            __m128 nLocal61 = nLocal60;
            sub_0000000141801700((Object_141801700*)(&nLocal3), (Object_141801700_1*)(&nLocal61));
            __m128 nLocal62 = nLocal53;
            __m128 nLocal63 = nLocal26;
            __m128 nLocal64 = sub_00000001414DCC20(&nLocal63, &nLocal62);
            __m128 nLocal65 = nLocal64;
            sub_0000000141801700((Object_141801700*)(&nLocal4), (Object_141801700_1*)(&nLocal65));
            nLocal15 = nLocal19;
            nLocal7 = sub_000000014185D6B0((Object_14185D6B0*)pArg1, nLocal7);
        } while (nLocal7 != nLocal6);
    }
    __m128 nLocal66 = g_0000000141578010;
    sub_00000001418016B0((Object_1418016B0*)(&nLocal1), (Object_1418016B0_1*)(&nLocal66));
    __m128 nLocal67 = nLocal1;
    pArg1->f3C = bcGetX(&nLocal67);
    __m128 nLocal68 = sub_0000000141123A60(0.166666672f);
    __m128 nLocal69 = nLocal68;
    sub_00000001418016B0((Object_1418016B0*)(&nLocal3), (Object_1418016B0_1*)(&nLocal69));
    __m128 nLocal70 = g_0000000141578010;
    __m128 nLocal71 = g_0000000141578010;
    __m128 nLocal72 = sub_00000001414DCC20(&nLocal71, &nLocal70);
    __m128 nLocal73 = nLocal68;
    __m128 nLocal74 = nLocal72;
    __m128 nLocal75 = sub_00000001414DCC20(&nLocal74, &nLocal73);
    __m128 nLocal76 = nLocal75;
    sub_00000001418016B0((Object_1418016B0*)(&nLocal4), (Object_1418016B0_1*)(&nLocal76));
    __m128 nLocal77 = nLocal3;
    pArg1->f38 = bcGetX(&nLocal77);
    __m128 nLocal78 = nLocal3;
    if (dmGTZ(&nLocal78))
    {
        __m128 nLocal79 = nLocal3;
        __m128 nLocal80 = nLocal4;
        __m128 nLocal81 = bcSplat((Object_1418004F0*)(&nLocal80), (Object_1418004F0_1*)(&nLocal79));
        __m128 nLocal82 = nLocal2;
        __m128 nLocal83 = nLocal81;
        __m128 nLocal84 = sub_0000000141110BF0((Object_141110BF0*)(&nLocal83), (Object_141110BF0_1*)(&nLocal82));
        __m128 nLocal85 = nLocal84;
        *(Object_14185E050_2*)(&pArg1->n20) = sub_000000014046D230(&nLocal85);
        return;
    }
    __m128 nLocal86 = nLocal2;
    *(Object_14185E050_2*)(&pArg1->n20) = sub_000000014046D230(&nLocal86);
}
