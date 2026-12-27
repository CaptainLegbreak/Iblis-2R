// The Debug build's source for this function (Iblis-2R-Debug 0x141896BB0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "intrin.h"
#include <xmmintrin.h>
#include <stdbool.h>
#include <stddef.h>
namespace dbg_14189CD50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14189CD50;
struct Object_14189CD50_1;
struct Object_14189CD50
{
    void* p00;                          // 0x00
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};
struct Object_14189CD50_1
{
    void* _unk0x00[12];
};

static __forceinline void* sub_000000014189CD50(Object_14189CD50* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_14189CD50_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14189CE30 {
#define BC_ASSERT(...) ((void)0)
struct Object_14189CE30;
struct Object_14189CE30_1;
struct Object_14189CE30_1
{
    char _unk0x00[0x110];
};
struct Object_14189CE30
{
    void* sub_000000014189CE30(int index);
    Object_14189CE30_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_14189CE30::sub_000000014189CE30(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_14189D010 {
#define BC_ASSERT(...) ((void)0)
struct Object_14189D010;
struct Object_14189D010_1;
struct Object_14189D010_1
{
    char _unk0x00[0x120];
};
struct Object_14189D010
{
    void* sub_000000014189D010(int index);
    Object_14189D010_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_14189D010::sub_000000014189D010(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_14189D090 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14189D090;
struct Object_14189D090_1;
struct Object_14189D090
{
    void* p00;                          // 0x00
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};
struct Object_14189D090_1
{
    void* _unk0x00[58];
};

static __forceinline void* sub_000000014189D090(Object_14189D090* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_14189D090_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14189D190 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14189D190;
struct Object_14189D190_1;
struct Object_14189D190
{
    void* p00;                          // 0x00
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};
struct Object_14189D190_1
{
    void* _unk0x00[92];
};

static __forceinline void* sub_000000014189D190(Object_14189D190* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_14189D190_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14189D290 {
#define BC_ASSERT(...) ((void)0)
struct Object_14189D290;
struct Object_14189D290_1;
struct Object_14189D290_1
{
    char _unk0x00[0x310];
};
struct Object_14189D290
{
    void* sub_000000014189D290(int index);
    Object_14189D290_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_14189D290::sub_000000014189D290(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_14189D390 {
#define BC_ASSERT(...) ((void)0)
struct Object_14189D390;
struct Object_14189D390_1;
struct Object_14189D390_1
{
    char _unk0x00[0x180];
};
struct Object_14189D390
{
    void* sub_000000014189D390(int index);
    Object_14189D390_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_14189D390::sub_000000014189D390(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_14189D490 {
#define BC_ASSERT(...) ((void)0)
struct Object_14189D490;
struct Object_14189D490_1;
struct Object_14189D490_1
{
    char _unk0x00[0x200];
};
struct Object_14189D490
{
    void* sub_000000014189D490(int index);
    Object_14189D490_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_14189D490::sub_000000014189D490(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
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
namespace dbg_1418004B0 {
typedef struct Object_1413D5870 Object_1413D5870;
struct Object_1413D5870
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 bcNegate(Object_1413D5870* pArg1)
{
    __m128 nLocal1 = _mm_set1_ps(-0.0f);
    __m128 nLocal2 = _mm_xor_ps(nLocal1, pArg1->n00);
    return nLocal2;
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
namespace dbg_141801750 {
struct Object_141801750;
struct Object_141801750_1;
struct Object_141801750
{
    __m128 n00;                         // 0x00
};
struct Object_141801750_1
{
    __m128 n00;                         // 0x00
};

static __forceinline void* sub_0000000141801750(Object_141801750* pArg1, Object_141801750_1* pArg2)
{
    pArg1->n00 = _mm_sub_ps(pArg1->n00, pArg2->n00);
    return pArg1;
}

}
namespace dbg_141906A80 {
struct Object_141801700;
struct Object_141801700_1;
struct Object_141906A80;
struct Object_141906A80_1;
struct Object_141906A80_2;
struct Object_141906A80_3;
struct Object_141906A80
{
    char _unk0x00[0x90];
    float f90;                          // 0x90
    float f94;                          // 0x94
    char _unk0x98[0x30];
    int nC8;                            // 0xC8
    int nCC;                            // 0xCC
};
struct Object_141906A80_1
{
    __m128 n00;                         // 0x00
    char _unk0x10[0x10];
};
struct Object_141906A80_2
{
    char _unk0x00[0x48];
    void* p48;                          // 0x48
};
struct Object_141906A80_3
{
    char _unk0x00[0x10];
    __m128 n10;                         // 0x10
    __m128 n20;                         // 0x20
    __m128 n30;                         // 0x30
    __m128 n40;                         // 0x40
};

static __forceinline __m128 sub_0000000141110BB0(void* a0, void* a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)a0, (dbg_141110BB0::Object_141110BB0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141110BF0(void* a0, void* a1) { auto r_ = dbg_141110BF0::sub_0000000141110BF0((dbg_141110BF0::Object_141110BF0*)a0, (dbg_141110BF0::Object_141110BF0_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001414DCC20(void* a0, void* a1) { auto r_ = dbg_1414DCC20::sub_00000001414DCC20((dbg_1414DCC20::Object_141123870*)a0, (dbg_1414DCC20::Object_141123870_1*)a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001418004B0(void* a0) { auto r_ = dbg_1418004B0::bcNegate((dbg_1418004B0::Object_1413D5870*)a0); return *(__m128*)&r_; }
static __forceinline void* sub_0000000141801700(Object_141801700* a0, Object_141801700_1* a1) { return (void*)dbg_141801700::sub_0000000141801700((dbg_141801700::Object_141801700*)a0, (dbg_141801700::Object_141801700_1*)a1); }
static __forceinline void* sub_0000000141801750(void* a0, void* a1) { return (void*)dbg_141801750::sub_0000000141801750((dbg_141801750::Object_141801750*)a0, (dbg_141801750::Object_141801750_1*)a1); }

static __forceinline void sub_0000000141906A80(Object_141906A80_3* pArg1, Object_141906A80_2* pArg2, Object_141906A80* pArg3)
{
    int nLocal1 = pArg3->nC8;
    int nLocal2 = pArg3->nCC;
    __m128 nLocal3 = ((Object_141906A80_1*)pArg2->p48)[nLocal1].n00;
    __m128 nLocal4 = ((Object_141906A80_1*)pArg2->p48)[nLocal2].n00;
    __m128 nLocal5 = nLocal3;
    __m128 nLocal6 = nLocal4;
    __m128 nLocal7 = sub_0000000141110BB0(&nLocal6, &nLocal5);
    __m128 nLocal8 = pArg1->n20;
    __m128 nLocal9 = pArg1->n30;
    __m128 nLocal10 = sub_00000001414DCC20(&nLocal9, &nLocal8);
    __m128 nLocal11 = pArg1->n40;
    __m128 nLocal12 = nLocal7;
    __m128 nLocal13 = sub_0000000141110BF0(&nLocal12, &nLocal11);
    __m128 nLocal14 = nLocal10;
    __m128 nLocal15 = nLocal13;
    __m128 nLocal16 = sub_0000000141110BF0(&nLocal15, &nLocal14);
    __m128 nLocal17 = pArg1->n10;
    __m128 nLocal18 = sub_00000001418004B0(&nLocal17);
    __m128 nLocal19 = nLocal16;
    __m128 nLocal20 = nLocal18;
    __m128 nLocal21 = sub_00000001414DCC20(&nLocal20, &nLocal19);
    __m128 nLocal22 = nLocal21;
    sub_0000000141801700((Object_141801700*)(&pArg1->n20), (Object_141801700_1*)(&nLocal22));
    __m128 nLocal23 = sub_0000000141123A60(pArg3->f90);
    __m128 nLocal24 = nLocal21;
    __m128 nLocal25 = nLocal23;
    __m128 nLocal26 = sub_00000001414DCC20(&nLocal25, &nLocal24);
    __m128 nLocal27 = nLocal26;
    sub_0000000141801750(&nLocal3, &nLocal27);
    __m128 nLocal28 = sub_0000000141123A60(pArg3->f94);
    __m128 nLocal29 = nLocal21;
    __m128 nLocal30 = nLocal28;
    __m128 nLocal31 = sub_00000001414DCC20(&nLocal30, &nLocal29);
    __m128 nLocal32 = nLocal31;
    sub_0000000141801700((Object_141801700*)(&nLocal4), (Object_141801700_1*)(&nLocal32));
    ((Object_141906A80_1*)pArg2->p48)[nLocal1].n00 = nLocal3;
    ((Object_141906A80_1*)pArg2->p48)[nLocal2].n00 = nLocal4;
}

}
#define BC_ASSERT(...) ((void)0)
struct Object_141896BB0;
struct Object_141896BB0_1;
struct Object_141896BB0_1
{
    char _unk0x00[0x718];
    unsigned char n718;                     // 0x718
    char _unk0x719[0x17];
    unsigned char n730;                     // 0x730
    char _unk0x731[0x2F];
    unsigned char n760;                     // 0x760
    char _unk0x761[0x17];
    unsigned char n778;                     // 0x778
    char _unk0x779[0x17];
    unsigned char n790;                     // 0x790
    char _unk0x791[0x17];
    unsigned char n7A8;                     // 0x7A8
    char _unk0x7A9[0x17];
    unsigned char n7C0;                     // 0x7C0
    char _unk0x7C1[0x17];
    unsigned char n7D8;                     // 0x7D8
};
struct Object_141896BB0
{
    char _unk0x00[0xA4];
    char cA4;                               // 0xA4
    char _unk0xA5[0x3];
    int nA8;                                // 0xA8
};

static __forceinline void* sub_000000014189CD50(void* a0, int a1) { return (void*)dbg_14189CD50::sub_000000014189CD50((dbg_14189CD50::Object_14189CD50*)a0, a1); }
static __forceinline void* sub_000000014189CE30(void* a0, int a1) { return (void*)((dbg_14189CE30::Object_14189CE30*)a0)->sub_000000014189CE30(a1); }
static __forceinline void* sub_000000014189D010(void* a0, int a1) { return (void*)((dbg_14189D010::Object_14189D010*)a0)->sub_000000014189D010(a1); }
static __forceinline void* sub_000000014189D090(void* a0, int a1) { return (void*)dbg_14189D090::sub_000000014189D090((dbg_14189D090::Object_14189D090*)a0, a1); }
static __forceinline void* sub_000000014189D190(void* a0, int a1) { return (void*)dbg_14189D190::sub_000000014189D190((dbg_14189D190::Object_14189D190*)a0, a1); }
static __forceinline void* sub_000000014189D290(void* a0, int a1) { return (void*)((dbg_14189D290::Object_14189D290*)a0)->sub_000000014189D290(a1); }
static __forceinline void* sub_000000014189D390(void* a0, int a1) { return (void*)((dbg_14189D390::Object_14189D390*)a0)->sub_000000014189D390(a1); }
static __forceinline void* sub_000000014189D490(void* a0, int a1) { return (void*)((dbg_14189D490::Object_14189D490*)a0)->sub_000000014189D490(a1); }
static __forceinline void sub_0000000141906A80(void* a0, void* a1, void* a2) { dbg_141906A80::sub_0000000141906A80((dbg_141906A80::Object_141906A80_3*)a0, (dbg_141906A80::Object_141906A80_2*)a1, (dbg_141906A80::Object_141906A80*)a2); }
void sub_00000001407372C0(void*, void*, void*);   // 0x00000001407372C0
void sub_000000014072E3B0(void*, void*, void*);   // 0x000000014072E3B0
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_00000001407388D0(void*, void*, void*);   // 0x00000001407388D0
void sub_000000014072F6B0(void*, void*, void*);   // 0x000000014072F6B0
void sub_0000000140732A00(void*, void*, void*);   // 0x0000000140732A00
void sub_000000014072CC80(void*, void*, void*);   // 0x000000014072CC80
void sub_0000000140735620(void*, void*, void*);   // 0x0000000140735620

// 0x0000000140712EA0
void sub_0000000140712EA0(Object_141896BB0* pArg1, Object_141896BB0_1* pArg2, void* pArg3)
{
    void* pLocal1;
    void* pLocal2;
    void* pLocal3;
    void* pLocal4;
    void* pLocal5;
    void* pLocal6;
    void* pLocal7;
    void* pLocal8;
    void* pLocal9;
    void* pLocal10;
    void* pLocal11;
    void* pLocal12;
    void* pLocal13;
    void* pLocal14;
    void* pLocal15;
    void* pLocal16;
    switch (pArg1->cA4)
    {
    case 1:
        pLocal16 = &pArg2->n718;
        pLocal15 = sub_000000014189CD50(pLocal16, pArg1->nA8);
        sub_0000000141906A80(pLocal15, pArg3, pArg1);
        break;
    case 2:
        pLocal14 = &pArg2->n730;
        pLocal13 = sub_000000014189CE30(pLocal14, pArg1->nA8);
        sub_00000001407372C0(pLocal13, pArg3, pArg1);
        break;
    case 3:
        break;
    case 4:
        pLocal12 = &pArg2->n760;
        pLocal11 = sub_000000014189D010(pLocal12, pArg1->nA8);
        sub_000000014072E3B0(pLocal11, pArg3, pArg1);
        break;
    case 5:
        pLocal10 = &pArg2->n778;
        pLocal9 = sub_000000014189D090(pLocal10, pArg1->nA8);
        sub_00000001407388D0(pLocal9, pArg3, pArg1);
        break;
    case 6:
        pLocal8 = &pArg2->n790;
        pLocal7 = sub_000000014189D190(pLocal8, pArg1->nA8);
        sub_000000014072F6B0(pLocal7, pArg3, pArg1);
        break;
    case 7:
        pLocal6 = &pArg2->n7A8;
        pLocal5 = sub_000000014189D290(pLocal6, pArg1->nA8);
        sub_0000000140732A00(pLocal5, pArg3, pArg1);
        break;
    case 8:
        pLocal4 = &pArg2->n7C0;
        pLocal3 = sub_000000014189D390(pLocal4, pArg1->nA8);
        sub_000000014072CC80(pLocal3, pArg3, pArg1);
        break;
    case 9:
        pLocal2 = &pArg2->n7D8;
        pLocal1 = sub_000000014189D490(pLocal2, pArg1->nA8);
        sub_0000000140735620(pLocal1, pArg3, pArg1);
        break;
    default:
        BC_ASSERT(false);
    }
}
