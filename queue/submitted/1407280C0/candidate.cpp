// The Debug build's source for this function (Iblis-2R-Debug 0x1418F5710) with the calls the Release build inlines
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
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141801700;
struct Object_141801700_1;
struct Object_1418F5710;
struct Object_1418F5710_1;
struct Object_1418F5710_2;
struct Object_1418F5710_3;
struct Object_1418F5710_4;
struct Object_1418F5710_5;
struct Object_1418F5710_6;
struct Object_1418F5710
{
    char _unk0x00[0x8];
    Object_1418F5710_2* p08;            // 0x08
    char _unk0x10[0x20];
    __m128 n30;                         // 0x30
    __m128 n40;                         // 0x40
    __m128 n50;                         // 0x50
    int n60;                            // 0x60
};
struct Object_1418F5710_1
{
    char _unk0x00[0x30];
    __m128 n30;                         // 0x30
};
struct Object_1418F5710_2
{
    char _unk0x00[0x8];
    Object_1418F5710_1* p08;            // 0x08
};
struct Object_1418F5710_3
{
    char _unk0x00[0x8];
    Object_1418F5710_4* p08;            // 0x08
    char _unk0x10[0x10];
    void* p20;                          // 0x20
};
struct Object_1418F5710_4
{
    char _unk0x00[0x30];
    __m128 n30;                         // 0x30
};
struct Object_1418F5710_5
{
    char _unk0x00[0x30];
    __m128 n30;                         // 0x30
};
struct Object_1418F5710_6
{
    char _unk0x00[0x8];
    Object_1418F5710_5* p08;            // 0x08
};

// static: the link saw that nothing takes this global's address, so stores through pointers leave it alone
static __m128 g_0000000145FFE340;
static __forceinline __m128 sub_0000000141110BB0(void* a0, void* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BF0(void* a0, void* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001413D5490(void* a0) { auto r_ = dbg_1413D5490::sub_00000001413D5490((dbg_1413D5490::Object_1413D5490*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 bcCross(void* a0, void* a1) { auto r_ = dbg_1414DD240::bcCross(*(__m128*)a0, *(__m128*)a1); return *(__m128*)&r_; }
static __forceinline bool bcIsZeroSafe3(void* a0) { return dbg_1414E7350::bcIsZeroSafe3((dbg_1414E7350::Object_1414E7350*)a0); }
static __forceinline __m128 bcNormalize3(void* a0) { auto r_ = dbg_1414E73F0::bcNormalize3((void*)a0); return *(__m128*)&r_; }
static __forceinline void* sub_0000000141801700(Object_141801700* a0, Object_141801700_1* a1) { return (void*)dbg_141801700::sub_0000000141801700((dbg_141801700::Object_141801700*)a0, (dbg_141801700::Object_141801700_1*)a1); }

// 0x00000001407280C0
void sub_00000001407280C0(Object_1418F5710* pArg1)
{
    pArg1->n40 = g_0000000145FFE340;
    pArg1->n30 = g_0000000145FFE340;
    pArg1->n60 = 0;
    __m128 nLocal1 = pArg1->p08->p08->n30;
    Object_1418F5710_3* pLocal2 = (Object_1418F5710_3*)pArg1->p08;
    do
    {
        Object_1418F5710_6* pLocal3 = (Object_1418F5710_6*)pLocal2->p20;
        __m128 nLocal4 = nLocal1;
        __m128 nLocal5 = pLocal2->p08->n30;
        __m128 nLocal6 = sub_0000000141110BB0(&nLocal5, &nLocal4);
        __m128 nLocal7 = nLocal1;
        __m128 nLocal8 = pLocal3->p08->n30;
        __m128 nLocal9 = sub_0000000141110BB0(&nLocal8, &nLocal7);
        __m128 nLocal10 = nLocal9;
        __m128 nLocal11 = nLocal6;
        __m128 nLocal12 = bcCross(&nLocal11, &nLocal10);
        __m128 nLocal13 = nLocal12;
        sub_0000000141801700((Object_141801700*)(&pArg1->n30), (Object_141801700_1*)(&nLocal13));
        __m128 nLocal14 = nLocal6;
        sub_0000000141801700((Object_141801700*)(&pArg1->n40), (Object_141801700_1*)(&nLocal14));
        pLocal2 = (Object_1418F5710_3*)pLocal3;
        ++pArg1->n60;
    } while ((void*)pLocal2 != pArg1->p08);
    __m128 nLocal15 = pArg1->n30;
    __m128 nLocal16 = sub_00000001413D5490(&nLocal15);
    __m128 nLocal17 = sub_0000000141123A60(0.5f);
    __m128 nLocal18 = nLocal16;
    __m128 nLocal19 = nLocal17;
    __m128 nLocal20 = sub_00000001414DCC20(&nLocal19, &nLocal18);
    pArg1->n50 = nLocal20;
    __m128 nLocal21 = pArg1->n30;
    if (bcIsZeroSafe3(&nLocal21))
    {
        __m128 nLocal22 = pArg1->n30;
        __m128 nLocal23 = bcNormalize3(&nLocal22);
        pArg1->n30 = nLocal23;
    }
    else
    {
        pArg1->n30 = g_0000000145FFE340;
    }
    BC_ASSERT_TEXT(pArg1->n60 > 0, "m_vertexCount > 0");
    __m128 nLocal24 = pArg1->n40;
    __m128 nLocal25 = sub_0000000141123A60(1.0f / (float)pArg1->n60);
    __m128 nLocal26 = nLocal25;
    __m128 nLocal27 = nLocal24;
    __m128 nLocal28 = nLocal26;
    __m128 nLocal29 = sub_00000001414DCC20(&nLocal28, &nLocal27);
    __m128 nLocal30 = nLocal1;
    __m128 nLocal31 = nLocal29;
    __m128 nLocal32 = sub_0000000141110BF0(&nLocal31, &nLocal30);
    pArg1->n40 = nLocal32;
}
