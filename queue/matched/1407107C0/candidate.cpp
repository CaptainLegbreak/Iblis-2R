// The Debug build's source for this function (Iblis-2R-Debug 0x14187F8B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "intrin.h"
#include <xmmintrin.h>
#include <stdbool.h>
#include <stddef.h>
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
namespace dbg_1414DD330 {
typedef struct Object_1414DD330 Object_1414DD330;
typedef struct Object_1414DD330_1 Object_1414DD330_1;
struct Object_1414DD330
{
    __m128 n00;                         // 0x00
};
struct Object_1414DD330_1
{
    __m128 n00;                         // 0x00
};

extern __m128 g_0000000141738B90;   // 0x0000000141738B90
// iblis: differs the debug build's source gives it this type

static __forceinline __m128 sub_00000001414DD330(Object_1414DD330_1* pArg1, Object_1414DD330* pArg2)
{
    __m128 nLocal1 = g_0000000141738B90;
    __m128 nLocal2 = nLocal1;
    __m128 nLocal3 = _mm_setr_ps(-0.0f, 0.0f, 0.0f, -0.0f);
    __m128 nLocal4 = nLocal3;
    __m128 nLocal5 = _mm_setr_ps(0.0f, -0.0f, 0.0f, -0.0f);
    __m128 nLocal6 = nLocal5;
    __m128 nLocal7 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 0);
    __m128 nLocal8 = nLocal7;
    __m128 nLocal9 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 85);
    __m128 nLocal10 = nLocal9;
    __m128 nLocal11 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 170);
    __m128 nLocal12 = nLocal11;
    __m128 nLocal13 = _mm_shuffle_ps(pArg2->n00, pArg2->n00, 255);
    __m128 nLocal14 = nLocal13;
    __m128 nLocal15 = _mm_shuffle_ps(pArg1->n00, pArg1->n00, 27);
    __m128 nLocal16 = nLocal15;
    __m128 nLocal17 = _mm_shuffle_ps(pArg1->n00, pArg1->n00, 78);
    __m128 nLocal18 = nLocal17;
    __m128 nLocal19 = _mm_shuffle_ps(pArg1->n00, pArg1->n00, 177);
    __m128 nLocal20 = nLocal19;
    __m128 nLocal21 = _mm_mul_ps(pArg1->n00, nLocal14);
    __m128 nLocal22 = nLocal21;
    __m128 nLocal23 = _mm_xor_ps(nLocal16, nLocal2);
    __m128 nLocal24 = _mm_mul_ps(nLocal8, nLocal23);
    __m128 nLocal25 = _mm_add_ps(nLocal24, nLocal22);
    nLocal22 = nLocal25;
    __m128 nLocal26 = _mm_xor_ps(nLocal18, nLocal4);
    __m128 nLocal27 = _mm_mul_ps(nLocal10, nLocal26);
    __m128 nLocal28 = _mm_add_ps(nLocal27, nLocal22);
    nLocal22 = nLocal28;
    __m128 nLocal29 = _mm_xor_ps(nLocal20, nLocal6);
    __m128 nLocal30 = _mm_mul_ps(nLocal12, nLocal29);
    __m128 nLocal31 = _mm_add_ps(nLocal30, nLocal22);
    nLocal22 = nLocal31;
    return nLocal22;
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
namespace dbg_14185AB30 {
struct Object_14185AB30;
struct Object_14185AB30
{
    char _unk0x00[0x10];
    long long n10;                          // 0x10
    int n18;                                // 0x18
};

static __forceinline void* sub_000000014185AB30(Object_14185AB30* pArg1, int nArg2)
{
    long long nLocal1 = (long long)(nArg2 * pArg1->n18) + pArg1->n10;
    return (void*)nLocal1;
}

}
namespace dbg_14187FF20 {
struct Object_14187FF20;
struct Object_14187FF20
{
    long long n00;                          // 0x00
    char _unk0x08[0x10];
    int n18;                                // 0x18
};

static __forceinline void* sub_000000014187FF20(Object_14187FF20* pArg1, int nArg2)
{
    long long nLocal1 = (long long)(nArg2 * pArg1->n18) + pArg1->n00;
    return (void*)nLocal1;
}

}
namespace dbg_14187FF60 {
typedef __declspec(align(1)) __m128 Vector4;     // four floats at any address

struct Object_14185AA70;
struct Object_14185AA70
{
    long long n00;                          // 0x00
    char _unk0x08[0x10];
    int n18;                                // 0x18
};

static __forceinline void* sub_000000014187FF60(Object_14185AA70* pArg1, void* pArg2, int nArg3)
{
    long long nLocal1 = (long long)(nArg3 * pArg1->n18) + pArg1->n00;
    *(Vector4*)pArg2 = *(Vector4*)nLocal1;
    return pArg2;
}

}
namespace dbg_14187FFC0 {
struct Object_14187FFC0;
struct Object_14187FFC0
{
    char _unk0x00[0x8];
    long long n08;                          // 0x08
    char _unk0x10[0x8];
    int n18;                                // 0x18
};

static __forceinline void* sub_000000014187FFC0(Object_14187FFC0* pArg1, int nArg2)
{
    long long nLocal1 = (long long)(nArg2 * pArg1->n18) + pArg1->n08;
    return (void*)nLocal1;
}

}
namespace dbg_141880010 {
struct Object_14185AAD0;
struct Object_14185AAD0_1;
struct Object_14185AAD0_2;
struct Object_14185AAD0
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    char _unk0x10[0x8];
    int n18;                            // 0x18
};
struct Object_14185AAD0_1
{
    __m128 n00;                         // 0x00
};
struct Object_14185AAD0_2
{
    __m128 n00;                         // 0x00
};

static __forceinline void* sub_0000000141880010(Object_14185AAD0* pArg1, Object_14185AAD0_1* pArg2, int nArg3)
{
    Object_14185AAD0_2* pLocal1 = (Object_14185AAD0_2*)((char*)pArg1->p08 + nArg3 * pArg1->n18);
    pArg2->n00 = pLocal1->n00;
    return pArg2;
}

}
namespace dbg_141880070 {
struct Object_14185AB80;
struct Object_14185AB80_1;
struct Object_14185AB80_2;
struct Object_14185AB80
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
    int n18;                            // 0x18
};
struct Object_14185AB80_1
{
    __m128 n00;                         // 0x00
};
struct Object_14185AB80_2
{
    __m128 n00;                         // 0x00
};

static __forceinline void* sub_0000000141880070(Object_14185AB80* pArg1, Object_14185AB80_1* pArg2, int nArg3)
{
    Object_14185AB80_2* pLocal1 = (Object_14185AB80_2*)((char*)pArg1->p10 + nArg3 * pArg1->n18);
    pArg2->n00 = pLocal1->n00;
    return pArg2;
}

}
struct Object_14185AB30;
struct Object_14187FF20;
struct Object_14187FFC0;
struct Object_14187F8B0;
struct Object_14187F8B0_1;
struct Object_14187F8B0_2;
struct Object_14187F8B0_3;
struct Object_14187F8B0_4;
struct Object_14187F8B0_5;
struct Object_14187F8B0_6;
struct Object_14187F8B0_7;
struct Object_14187F8B0_8;
struct Object_14187F8B0_9;
struct Object_14187F8B0_10;
struct Object_14187F8B0_11;
struct Object_14187F8B0_12;
struct Object_14187F8B0
{
    void* p00;                          // 0x00
    char _unk0x08[0x18];
    int n20;                            // 0x20
};
struct Object_14187F8B0_1
{
    __m128 n00;                         // 0x00
};
struct Object_14187F8B0_2
{
    __m128 n00;                         // 0x00
};
struct Object_14187F8B0_3
{
    void* _unk0x00[2];
};
struct Object_14187F8B0_4
{
    __m128 n00;                         // 0x00
};
struct Object_14187F8B0_5
{
    __m128 n00;                         // 0x00
};
struct Object_14187F8B0_6
{
    __m128 n00;                         // 0x00
};
struct Object_14187F8B0_7
{
    void* _unk0x00[2];
};
struct Object_14187F8B0_8
{
    __m128 n00;                         // 0x00
};
struct Object_14187F8B0_9
{
    void* _unk0x00[2];
};
struct Object_14187F8B0_10
{
    void* _unk0x00[2];
};
struct Object_14187F8B0_11
{
    void* _unk0x00[2];
};
struct Object_14187F8B0_12
{
    void* _unk0x00[2];
};

static __forceinline __m128 sub_0000000141110BF0(void* a0, void* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DD330(void* a0, void* a1) { auto r_ = dbg_1414DD330::sub_00000001414DD330((dbg_1414DD330::Object_1414DD330_1*)a0, (dbg_1414DD330::Object_1414DD330*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DD6D0(void* a0, void* a1) { auto r_ = dbg_1414DD6D0::sub_00000001414DD6D0((dbg_1414DD6D0::Object_1414DD6D0*)a0, (dbg_1414DD6D0::Object_1414DD6D0_1*)a1); return *(__m128*)&r_; }
static __forceinline void* sub_000000014185AB30(Object_14185AB30* a0, int a1) { return (void*)dbg_14185AB30::sub_000000014185AB30((dbg_14185AB30::Object_14185AB30*)a0, a1); }
static __forceinline void* sub_000000014187FF20(Object_14187FF20* a0, int a1) { return (void*)dbg_14187FF20::sub_000000014187FF20((dbg_14187FF20::Object_14187FF20*)a0, a1); }
static __forceinline void* sub_000000014187FF60(void* a0, void* a1, int a2) { return (void*)dbg_14187FF60::sub_000000014187FF60((dbg_14187FF60::Object_14185AA70*)a0, (void*)a1, a2); }
static __forceinline void* sub_000000014187FFC0(Object_14187FFC0* a0, int a1) { return (void*)dbg_14187FFC0::sub_000000014187FFC0((dbg_14187FFC0::Object_14187FFC0*)a0, a1); }
static __forceinline void* sub_0000000141880010(void* a0, void* a1, int a2) { return (void*)dbg_141880010::sub_0000000141880010((dbg_141880010::Object_14185AAD0*)a0, (dbg_141880010::Object_14185AAD0_1*)a1, a2); }
static __forceinline void* sub_0000000141880070(void* a0, void* a1, int a2) { return (void*)dbg_141880070::sub_0000000141880070((dbg_141880070::Object_14185AB80*)a0, (dbg_141880070::Object_14185AB80_1*)a1, a2); }

// 0x00000001407107C0
void sub_00000001407107C0(Object_14187F8B0* pArg1, void* pArg2, void* pArg3)
{
    int nLocal1 = 0;
    for (; nLocal1 < pArg1->n20; ++nLocal1)
    {
        short nLocal2 = (short)((unsigned short*)pArg1->p00)[nLocal1];
        if (nLocal2 != -1)
        {
            __m128 nLocal3 = ((Object_14187F8B0_1*)sub_000000014187FF20((Object_14187FF20*)pArg2, nLocal2))->n00;
            Object_14187F8B0_3 tLocal5;
            __m128 nLocal4 = ((Object_14187F8B0_2*)sub_000000014187FF60(pArg3, &tLocal5, nLocal1))->n00;
            __m128 nLocal6 = ((Object_14187F8B0_4*)sub_000000014185AB30((Object_14185AB30*)pArg2, nLocal2))->n00;
            __m128 nLocal7 = nLocal4;
            __m128 nLocal8 = nLocal6;
            __m128 nLocal9 = sub_00000001414DCC20(&nLocal8, &nLocal7);
            __m128 nLocal10 = nLocal9;
            __m128 nLocal11 = ((Object_14187F8B0_5*)sub_000000014187FFC0((Object_14187FFC0*)pArg2, nLocal2))->n00;
            __m128 nLocal12 = sub_00000001414DD6D0(&nLocal11, &nLocal10);
            __m128 nLocal13 = nLocal12;
            __m128 nLocal14 = nLocal3;
            __m128 nLocal15 = nLocal13;
            __m128 nLocal16 = sub_0000000141110BF0(&nLocal15, &nLocal14);
            ((Object_14187F8B0_1*)sub_000000014187FF20((Object_14187FF20*)pArg2, nLocal1))->n00 = nLocal16;
            Object_14187F8B0_7 tLocal18;
            __m128 nLocal17 = ((Object_14187F8B0_6*)sub_0000000141880010(pArg3, &tLocal18, nLocal1))->n00;
            __m128 nLocal19 = ((Object_14187F8B0_5*)sub_000000014187FFC0((Object_14187FFC0*)pArg2, nLocal2))->n00;
            __m128 nLocal20 = nLocal17;
            __m128 nLocal21 = nLocal19;
            __m128 nLocal22 = sub_00000001414DD330(&nLocal21, &nLocal20);
            ((Object_14187F8B0_5*)sub_000000014187FFC0((Object_14187FFC0*)pArg2, nLocal1))->n00 = nLocal22;
            Object_14187F8B0_9 tLocal24;
            __m128 nLocal23 = ((Object_14187F8B0_8*)sub_0000000141880070(pArg3, &tLocal24, nLocal1))->n00;
            ((Object_14187F8B0_4*)sub_000000014185AB30((Object_14185AB30*)pArg2, nLocal1))->n00 = nLocal23;
        }
        else
        {
            Object_14187F8B0_10 tLocal26;
            __m128 nLocal25 = ((Object_14187F8B0_2*)sub_000000014187FF60(pArg3, &tLocal26, nLocal1))->n00;
            ((Object_14187F8B0_1*)sub_000000014187FF20((Object_14187FF20*)pArg2, nLocal1))->n00 = nLocal25;
            Object_14187F8B0_11 tLocal28;
            __m128 nLocal27 = ((Object_14187F8B0_6*)sub_0000000141880010(pArg3, &tLocal28, nLocal1))->n00;
            ((Object_14187F8B0_5*)sub_000000014187FFC0((Object_14187FFC0*)pArg2, nLocal1))->n00 = nLocal27;
            Object_14187F8B0_12 tLocal30;
            __m128 nLocal29 = ((Object_14187F8B0_8*)sub_0000000141880070(pArg3, &tLocal30, nLocal1))->n00;
            ((Object_14187F8B0_4*)sub_000000014185AB30((Object_14185AB30*)pArg2, nLocal1))->n00 = nLocal29;
        }
    }
}
