// The Debug build's source for this function (Iblis-2R-Debug 0x1418E9740) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <emmintrin.h>
#include <xmmintrin.h>
#include "intrin.h"
#include <stdbool.h>
#include <stddef.h>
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
namespace dbg_1408A7690 {
struct alignas(16) Vector_1408A7690
{
    Vector_1408A7690() = default;
    Vector_1408A7690(int);
    float x, y, z, w;
};
static __forceinline __m128 bcVecSet(float fArg1, float fArg2, float fArg3, float fArg4)
{
    Vector_1408A7690 vResult;
    vResult.x = fArg1;
    vResult.y = fArg2;
    vResult.z = fArg3;
    vResult.w = fArg4;
    return *(__m128*)&vResult;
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
namespace dbg_1414DD240 {
static __forceinline __m128 bcCross(__m128 a, __m128 b)
{
    __m128 a_yzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 b_yzx = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 c = _mm_sub_ps(_mm_mul_ps(a, b_yzx), _mm_mul_ps(a_yzx, b));
    return _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
}

}
namespace dbg_1414DD6D0 {
typedef struct Object_1414DD6D0 Object_1414DD6D0;
typedef struct Object_1414DD6D0_1 Object_1414DD6D0_1;
struct Object_1414DD6D0
{
    __m128 n00;                         // 0x00
};
struct Object_1414DD6D0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcCross(__m128 a0, __m128 a1) { auto r_ = dbg_1414DD240::bcCross(*(__m128*)&a0, *(__m128*)&a1); return *(__m128*)&r_; }

static __forceinline __m128 sub_00000001414DD6D0(Object_1414DD6D0* pArg1, Object_1414DD6D0_1* pArg2)
{
    __m128 nLocal1 = bcCross(pArg1->n00, pArg2->n00);
    __m128 nLocal2 = _mm_shuffle_ps(pArg1->n00, pArg1->n00, 255);
    __m128 nLocal3 = nLocal2;
    __m128 nLocal4 = _mm_mul_ps(nLocal3, pArg2->n00);
    __m128 nLocal5 = _mm_add_ps(nLocal1, nLocal4);
    nLocal1 = nLocal5;
    __m128 nLocal6 = bcCross(pArg1->n00, nLocal1);
    nLocal1 = nLocal6;
    __m128 nLocal7 = _mm_add_ps(nLocal1, nLocal1);
    __m128 nLocal8 = _mm_add_ps(pArg2->n00, nLocal7);
    nLocal1 = nLocal8;
    return nLocal1;
}

}
namespace dbg_1414E75F0 {
struct Object_1414E75F0;
struct Object_1414E75F0_1;
struct Object_1414E75F0
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
};
struct Object_1414E75F0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_000000014046D1B0(void* a0, void* a1) { auto r_ = dbg_14046D1B0::sub_000000014046D1B0((dbg_14046D1B0::Object_141110BF0*)a0, (dbg_14046D1B0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DD6D0(void* a0, void* a1) { auto r_ = dbg_1414DD6D0::sub_00000001414DD6D0((dbg_1414DD6D0::Object_1414DD6D0*)a0, (dbg_1414DD6D0::Object_1414DD6D0_1*)a1); return *(__m128*)&r_; }

static __forceinline __m128 sub_00000001414E75F0(Object_1414E75F0* pArg1, Object_1414E75F0_1* pArg2)
{
    __m128 nLocal1 = pArg1->n00;
    __m128 nLocal2 = pArg2->n00;
    __m128 nLocal3 = pArg1->n10;
    __m128 nLocal4 = sub_00000001414DD6D0(&nLocal3, &nLocal2);
    __m128 nLocal5 = nLocal1;
    __m128 nLocal6 = nLocal4;
    return sub_000000014046D1B0(&nLocal6, &nLocal5);
}

}
namespace dbg_1417D4D50 {
struct IAllocator_415AEB00;
struct Object_1417D4D50;
struct Object_1417D4D50_1;
struct Object_1417D4D50
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};
struct Object_1417D4D50_1
{
    Object_1417D4D50* p00;              // 0x00
};

extern void* g_000000014ADD2A20;
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void* sub_00000001417D4D50(int nArg1, int nArg2, void* pArg3, int nArg4, void* pArg5)
{
    if (g_000000014ADD2A20)
    {
        void* pLocal1 = g_000000014ADD2A20;
        return ((void* (*)(int, int, void*, int, void*))pLocal1)(nArg1, nArg2, pArg3, nArg4, pArg5);
    }
    Object_1417D4D50_1* pLocal2 = (Object_1417D4D50_1*)bc::sub_0000000140B3AC60();
    void* pLocal3 = pLocal2->p00->p08;
    return ((void* (*)(void*, void*, void*))pLocal3)(pLocal2, (void*)(long long)nArg1, (void*)(long long)nArg2);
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
namespace dbg_1418041C0 {
struct Object_1418041C0;
struct Object_1418041C0
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001418041C0(Object_1418041C0* pArg1)
{
    return _mm_shuffle_ps(pArg1->n00, pArg1->n00, 0xFF);
}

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
namespace dbg_1418F4090 {
struct Object_1418F4090;
struct Object_1418F4090_1;
struct Object_1418F4090
{
    __m128 n00;                         // 0x00
};
struct Object_1418F4090_1
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
};

static __forceinline __m128 sub_000000014046D1B0(void* a0, void* a1) { auto r_ = dbg_14046D1B0::sub_000000014046D1B0((dbg_14046D1B0::Object_141110BF0*)a0, (dbg_14046D1B0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 bcDot3(void* a0, void* a1) { auto r_ = dbg_1406EA7D0::bcDot3(*(__m128*)a0, *(__m128*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DD6D0(void* a0, void* a1) { auto r_ = dbg_1414DD6D0::sub_00000001414DD6D0((dbg_1414DD6D0::Object_1414DD6D0*)a0, (dbg_1414DD6D0::Object_1414DD6D0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001418041C0(void* a0) { auto r_ = dbg_1418041C0::sub_00000001418041C0((dbg_1418041C0::Object_1418041C0*)a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001418061D0(void* a0, void* a1) { auto r_ = dbg_1418061D0::sub_00000001418061D0((dbg_1418061D0::Object_1418061D0*)a0, (dbg_1418061D0::Object_1418061D0_1*)a1); return *(__m128*)&r_; }

static __forceinline __m128 sub_00000001418F4090(Object_1418F4090_1* pArg1, Object_1418F4090* pArg2)
{
    __m128 nLocal2 = pArg2->n00;
    __m128 nLocal3 = pArg1->n10;
    __m128 nLocal1 = sub_00000001414DD6D0(&nLocal3, &nLocal2);
    __m128 nLocal4 = pArg1->n00;
    __m128 nLocal5 = nLocal1;
    __m128 nLocal6 = bcDot3(&nLocal5, &nLocal4);
    __m128 nLocal7 = pArg2->n00;
    __m128 nLocal8 = sub_00000001418041C0(&nLocal7);
    __m128 nLocal9 = nLocal6;
    __m128 nLocal10 = nLocal8;
    __m128 nLocal11 = sub_000000014046D1B0(&nLocal10, &nLocal9);
    __m128 nLocal12 = nLocal11;
    __m128 nLocal13 = nLocal1;
    __m128 nLocal14 = sub_00000001418061D0(&nLocal13, &nLocal12);
    nLocal1 = nLocal14;
    return nLocal1;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418CB690;
struct Object_1418E9740;
struct Object_1418E9740_1;
struct Object_1418E9740_2;
struct Object_1418E9740_3;
struct Object_1418E9740_4;
struct Object_1418E9740_3;
struct Object_1418E9740_6;
struct Object_1418E9740
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    unsigned char n20;                  // 0x20
    char _unk0x21[0xB];
    int n2C;                            // 0x2C
    int n30;                            // 0x30
    int n34;                            // 0x34
    float f38;                          // 0x38
    float f3C;                          // 0x3C
};
struct Object_1418E9740_1
{
    __m128 n00;                         // 0x00
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    float f3C;                          // 0x3C
    float f40;                          // 0x40
    float f44;                          // 0x44
};
struct Object_1418E9740_2
{
    int _unk0x00[3];
};
struct Object_1418E9740_3
{
    float f00;                          // 0x00
    float f04;                          // 0x04
    float f08;                          // 0x08
    float f0C;                          // 0x0C
};
struct Object_1418E9740_4
{
    long long _unk0x00[2];
};
struct Object_1418E9740_6
{
    int _unk0x00[1];
};

static __forceinline __m128 sub_000000014046D2F0(void* a0) { auto r_ = dbg_14046D2F0::sub_000000014046D2F0((dbg_14046D2F0::Vector3_14046D2F0 const*)a0); return *(__m128*)&r_; }
static __forceinline __m128 bcVecSet(float a0, float a1, float a2, float a3) { auto r_ = dbg_1408A7690::bcVecSet(a0, a1, a2, a3); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414E75F0(void* a0, void* a1) { auto r_ = dbg_1414E75F0::sub_00000001414E75F0((dbg_1414E75F0::Object_1414E75F0*)a0, (dbg_1414E75F0::Object_1414E75F0_1*)a1); return *(__m128*)&r_; }
static __forceinline void* sub_00000001417D4D50(int a0, int a1, void* a2, int a3, void* a4) { return (void*)dbg_1417D4D50::sub_00000001417D4D50(a0, a1, (void*)a2, a3, (void*)a4); }
struct BlockAllocator_140723DD0;
void* sub_0000000140727D00(BlockAllocator_140723DD0*, int, bool);   // 0x0000000140727D00
static __forceinline void* Call_sub_0000000140727D00(Object_1418CB690* a0, int a1, unsigned char a2) { return (void*)sub_0000000140727D00((BlockAllocator_140723DD0*)a0, a1, (bool)a2); }
static __forceinline __m128 sub_00000001418F4090(void* a0, void* a1) { auto r_ = dbg_1418F4090::sub_00000001418F4090((dbg_1418F4090::Object_1418F4090_1*)a0, (dbg_1418F4090::Object_1418F4090*)a1); return *(__m128*)&r_; }
extern "C" float powf(float, float);

// 0x000000014071B670
void sub_000000014071B670(Object_1418E9740_1* pArg1, Object_1418E9740* pArg2, void* pArg3, float fArg4, void* pArg5)
{
    BC_ASSERT_TEXT(pArg2->n2C <= 64, "data->m_vertexCount <= dm_maxPolytopeVertices");
    BC_ASSERT_TEXT(fArg4 >= 0.00999999978f, "scale >= dm_minScale");
    __m128 nLocal1 = sub_0000000141123A60(fArg4);
    __m128 nLocal2 = sub_000000014046D2F0(&pArg2->n20);
    __m128 nLocal3 = nLocal2;
    __m128 nLocal4 = nLocal1;
    __m128 nLocal5 = sub_00000001414DCC20(&nLocal4, &nLocal3);
    __m128 nLocal6 = nLocal5;
    __m128 nLocal7 = sub_00000001414E75F0(pArg3, &nLocal6);
    pArg1->n00 = nLocal7;
    pArg1->n30 = pArg2->n2C;
    pArg1->n34 = pArg2->n30;
    pArg1->n38 = pArg2->n34;
    pArg1->f3C = fArg4 * fArg4 * fArg4 * pArg2->f38;
    pArg1->f40 = fArg4 * fArg4 * pArg2->f3C;
    pArg1->f44 = powf(pArg1->f3C * 0.75f / 3.14159274f, 0.333333343f);
    if (pArg5)
    {
        pArg1->p10 = Call_sub_0000000140727D00((Object_1418CB690*)pArg5, (int)((long long)pArg1->n30 * 16), 0);
        pArg1->p18 = Call_sub_0000000140727D00((Object_1418CB690*)pArg5, (int)((long long)pArg1->n34 * 16), 0);
        pArg1->p20 = Call_sub_0000000140727D00((Object_1418CB690*)pArg5, pArg1->n34, 0);
        pArg1->p28 = Call_sub_0000000140727D00((Object_1418CB690*)pArg5, (int)((long long)pArg1->n38 << 2), 0);
    }
    else
    {
        pArg1->p10 = sub_00000001417D4D50((int)((long long)pArg1->n30 * 16), 16, (void*)"", 0, (void*)"");
        pArg1->p18 = sub_00000001417D4D50((int)((long long)pArg1->n34 * 16), 16, (void*)"", 0, (void*)"");
        pArg1->p20 = sub_00000001417D4D50(pArg1->n34, 16, (void*)"", 0, (void*)"");
        pArg1->p28 = sub_00000001417D4D50((int)((long long)pArg1->n38 << 2), 16, (void*)"", 0, (void*)"");
    }
    int nLocal8 = 0;
    for (; nLocal8 < pArg1->n30; ++nLocal8)
    {
        __m128 nLocal9 = sub_000000014046D2F0((Object_1418E9740_2*)pArg2->p00 + nLocal8);
        __m128 nLocal10 = nLocal9;
        __m128 nLocal11 = nLocal1;
        __m128 nLocal12 = sub_00000001414DCC20(&nLocal11, &nLocal10);
        __m128 nLocal13 = nLocal12;
        __m128 nLocal14 = sub_00000001414E75F0(pArg3, &nLocal13);
        ((__m128*)pArg1->p10)[nLocal8] = nLocal14;
    }
    int nLocal15 = 0;
    for (; nLocal15 < pArg1->n34; ++nLocal15)
    {
        Object_1418E9740_3 tLocal16;
        tLocal16 = *(Object_1418E9740_3*)((Object_1418E9740_4*)pArg2->p08 + nLocal15);
        __m128 nLocal17 = bcVecSet(tLocal16.f00, tLocal16.f04, tLocal16.f08, fArg4 * tLocal16.f0C);
        __m128 nLocal18 = nLocal17;
        __m128 nLocal19 = sub_00000001418F4090(pArg3, &nLocal18);
        ((__m128*)pArg1->p18)[nLocal15] = nLocal19;
        ((unsigned char*)pArg1->p20)[nLocal15] = ((unsigned char*)pArg2->p18)[nLocal15];
    }
    int nLocal20 = 0;
    for (; nLocal20 < pArg1->n38; ++nLocal20)
    {
        *(Object_1418E9740_6*)&((int*)pArg1->p28)[nLocal20] = *(Object_1418E9740_6*)&((int*)pArg2->p10)[nLocal20];
    }
}
