// The Debug build's source for this function (Iblis-2R-Debug 0x1418C4AE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <xmmintrin.h>
#include "intrin.h"
namespace dbg_1404AA3B0 {
static __forceinline void* sub_00000001404AA3B0(int* pArg1, int* pArg2)
{
    int* pLocal1 = *pArg1 > *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_140618580 {
struct Object_140618580;
struct Object_140618580_1;
struct Object_140618580
{
    int n00;                            // 0x00
};
struct Object_140618580_1
{
    int n00;                            // 0x00
};

static __forceinline void* sub_0000000140618580(Object_140618580* pArg1, Object_140618580_1* pArg2)
{
    void* pLocal1 = pArg1->n00 < pArg2->n00 ? (void*)pArg1 : (void*)pArg2;
    return pLocal1;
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
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418C4AE0;
struct Object_1418C4AE0_1;
struct Object_1418C4AE0_2;
struct Object_1418C4AE0_3;
struct Object_1418C4AE0_4;
struct Object_1418C4AE0
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    float f08;                          // 0x08
    int n0C;                            // 0x0C
    unsigned short n10;                 // 0x10
    char _unk0x12[0x6];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
};
struct Object_1418C4AE0_1
{
    int n00;                            // 0x00
};
struct Object_1418C4AE0_2
{
    int n00;                            // 0x00
};
struct Object_1418C4AE0_3
{
    float f00;                          // 0x00
    unsigned short n04;                 // 0x04
    unsigned char n06;                  // 0x06
    char _unk0x07[0x1];
};
struct Object_1418C4AE0_4
{
    char _unk0x00[0x30];
    __m128 a30[3];
    int a60[3];
    int a6C[3];
    unsigned char a78[4];
    int n7C;                            // 0x7C
    unsigned short n80;                 // 0x80
    unsigned short n82;                 // 0x82
};

static __forceinline void* bcMax(void* a0, void* a1) { return (void*)dbg_1404AA3B0::sub_00000001404AA3B0((int*)a0, (int*)a1); }
static __forceinline void* sub_0000000140618580(void* a0, void* a1) { return (void*)dbg_140618580::sub_0000000140618580((dbg_140618580::Object_140618580*)a0, (dbg_140618580::Object_140618580_1*)a1); }
static __forceinline __m128 bcVecSet(float a0, float a1, float a2, float a3) { auto r_ = dbg_1408A7690::bcVecSet(a0, a1, a2, a3); return *(__m128*)&r_; }

// 0x0000000140719730
void sub_0000000140719730(Object_1418C4AE0* pArg1, Object_1418C4AE0_4* pArg2, int nArg3)
{
    BC_ASSERT_TEXT(nArg3 >= 0 && nArg3 < pArg1->n0C, "0 <= index && index < m_triangleCount");
    BC_ASSERT_TEXT(pArg1->n00 >= 2 && pArg1->n04 >= 2, "m_countX >= 2 && m_countY >= 2");
    int nLocal1 = nArg3 >> 1;
    int nLocal2 = nLocal1 / (pArg1->n04 - 1);
    int nLocal3 = nLocal1 - nLocal2 * (pArg1->n04 - 1);
    int nLocal4 = nLocal2 + 1;
    int nLocal5 = nLocal3 + 1;
    void* pLocal6 = (void*)((long long*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal3];
    int nLocal7 = *(unsigned char*)((char*)&pLocal6 + 7);
    if (nLocal7 == 4)
    {
        BC_ASSERT_TEXT(false, "false");
        return;
    }
    int nLocal8 = nLocal2 - 1;
    int nLocal9 = nLocal3 - 1;
    int nLocal10 = nLocal4 + 1;
    int nLocal11 = nLocal5 + 1;
    int nLocal12 = 0;
    int nLocal13 = ((Object_1418C4AE0_1*)bcMax(&nLocal8, &nLocal12))->n00;
    int nLocal14 = 0;
    int nLocal15 = ((Object_1418C4AE0_1*)bcMax(&nLocal9, &nLocal14))->n00;
    int nLocal16 = pArg1->n00 - 1;
    int nLocal17 = ((Object_1418C4AE0_2*)sub_0000000140618580(&nLocal10, &nLocal16))->n00;
    int nLocal18 = pArg1->n04 - 1;
    int nLocal19 = ((Object_1418C4AE0_2*)sub_0000000140618580(&nLocal11, &nLocal18))->n00;
    int nLocal20 = pArg1->n04 * nLocal2 + nLocal3;
    int nLocal21 = pArg1->n04 * nLocal2 + nLocal5;
    int nLocal22 = pArg1->n04 * nLocal4 + nLocal3;
    int nLocal23 = pArg1->n04 * nLocal4 + nLocal5;
    int nLocal24 = pArg1->n04 * nLocal13 + nLocal3;
    int nLocal25 = pArg1->n04 * nLocal13 + nLocal5;
    int nLocal26 = pArg1->n04 * nLocal2 + nLocal15;
    int nLocal27 = pArg1->n04 * nLocal2 + nLocal19;
    int nLocal28 = pArg1->n04 * nLocal4 + nLocal15;
    int nLocal29 = pArg1->n04 * nLocal4 + nLocal19;
    int nLocal30 = pArg1->n04 * nLocal17 + nLocal3;
    int nLocal31 = pArg1->n04 * nLocal17 + nLocal5;
    float fLocal32 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal20].f00;
    float fLocal33 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal21].f00;
    float fLocal34 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal22].f00;
    float fLocal35 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal23].f00;
    float fLocal36 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal24].f00;
    float fLocal37 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal25].f00;
    float fLocal38 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal26].f00;
    float fLocal39 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal27].f00;
    float fLocal40 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal28].f00;
    float fLocal41 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal29].f00;
    float fLocal42 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal30].f00;
    float fLocal43 = ((Object_1418C4AE0_3*)pArg1->p18)[nLocal31].f00;
    float fLocal44 = (float)nLocal2 * pArg1->f08;
    float fLocal45 = (float)nLocal3 * pArg1->f08;
    float fLocal46 = fLocal44 - pArg1->f08;
    float fLocal47 = fLocal45 - pArg1->f08;
    float fLocal48 = fLocal44 + pArg1->f08;
    float fLocal49 = fLocal45 + pArg1->f08;
    float fLocal50 = fLocal48 + pArg1->f08;
    float fLocal51 = fLocal49 + pArg1->f08;
    bool nLocal52;
    if (!nLocal7)
    {
        nLocal52 = (nLocal2 & 1) == (nLocal3 & 1);
    }
    else
    {
        if (nLocal7 == 1)
        {
            nLocal52 = 1;
        }
        else
        {
            BC_ASSERT_TEXT(nLocal7 == 2, "cellType == dmCellType::e_negativeDiagonal");
            nLocal52 = 0;
        }
    }
    if (nLocal52)
    {
        if (!(nArg3 & 1))
        {
            ((__m128*)pArg2)[0] = bcVecSet(fLocal44, fLocal45, fLocal32, 0.0f);
            ((__m128*)pArg2)[1] = bcVecSet(fLocal48, fLocal45, fLocal34, 0.0f);
            ((__m128*)pArg2)[2] = bcVecSet(fLocal48, fLocal49, fLocal35, 0.0f);
            pArg2->a60[0] = nLocal20 + pArg1->n04 + 1;
            pArg2->a60[1] = nLocal22 + pArg1->n04 + 1;
            pArg2->a60[2] = nLocal23 + pArg1->n04 + 1;
            pArg2->a30[0] = bcVecSet(fLocal48, fLocal47, fLocal40, 0.0f);
            pArg2->a30[1] = bcVecSet(fLocal50, fLocal45, fLocal42, 0.0f);
            pArg2->a30[2] = bcVecSet(fLocal44, fLocal49, fLocal33, 0.0f);
            pArg2->a6C[0] = pArg1->n04 * nLocal4 + nLocal9 + pArg1->n04 + 1;
            pArg2->a6C[1] = pArg1->n04 * nLocal10 + nLocal3 + pArg1->n04 + 1;
            pArg2->a6C[2] = pArg1->n04 * nLocal2 + nLocal5 + pArg1->n04 + 1;
        }
        else
        {
            ((__m128*)pArg2)[0] = bcVecSet(fLocal44, fLocal45, fLocal32, 0.0f);
            ((__m128*)pArg2)[1] = bcVecSet(fLocal48, fLocal49, fLocal35, 0.0f);
            ((__m128*)pArg2)[2] = bcVecSet(fLocal44, fLocal49, fLocal33, 0.0f);
            pArg2->a60[0] = nLocal20 + pArg1->n04 + 1;
            pArg2->a60[1] = nLocal23 + pArg1->n04 + 1;
            pArg2->a60[2] = nLocal21 + pArg1->n04 + 1;
            pArg2->a30[0] = bcVecSet(fLocal48, fLocal45, fLocal34, 0.0f);
            pArg2->a30[1] = bcVecSet(fLocal44, fLocal51, fLocal39, 0.0f);
            pArg2->a30[2] = bcVecSet(fLocal46, fLocal49, fLocal37, 0.0f);
            pArg2->a6C[0] = pArg1->n04 * nLocal4 + nLocal3 + pArg1->n04 + 1;
            pArg2->a6C[1] = pArg1->n04 * nLocal2 + nLocal11 + pArg1->n04 + 1;
            pArg2->a6C[2] = pArg1->n04 * nLocal8 + nLocal5 + pArg1->n04 + 1;
        }
    }
    else
    {
        if (!(nArg3 & 1))
        {
            ((__m128*)pArg2)[0] = bcVecSet(fLocal44, fLocal45, fLocal32, 0.0f);
            ((__m128*)pArg2)[1] = bcVecSet(fLocal48, fLocal45, fLocal34, 0.0f);
            ((__m128*)pArg2)[2] = bcVecSet(fLocal44, fLocal49, fLocal33, 0.0f);
            pArg2->a60[0] = nLocal20 + pArg1->n04 + 1;
            pArg2->a60[1] = nLocal22 + pArg1->n04 + 1;
            pArg2->a60[2] = nLocal21 + pArg1->n04 + 1;
            pArg2->a30[0] = bcVecSet(fLocal44, fLocal47, fLocal38, 0.0f);
            pArg2->a30[1] = bcVecSet(fLocal48, fLocal49, fLocal35, 0.0f);
            pArg2->a30[2] = bcVecSet(fLocal46, fLocal45, fLocal36, 0.0f);
            pArg2->a6C[0] = pArg1->n04 * nLocal2 + nLocal9 + pArg1->n04 + 1;
            pArg2->a6C[1] = pArg1->n04 * nLocal4 + nLocal5 + pArg1->n04 + 1;
            pArg2->a6C[2] = pArg1->n04 * nLocal8 + nLocal3 + pArg1->n04 + 1;
        }
        else
        {
            ((__m128*)pArg2)[0] = bcVecSet(fLocal48, fLocal45, fLocal34, 0.0f);
            ((__m128*)pArg2)[1] = bcVecSet(fLocal48, fLocal49, fLocal35, 0.0f);
            ((__m128*)pArg2)[2] = bcVecSet(fLocal44, fLocal49, fLocal33, 0.0f);
            pArg2->a60[0] = nLocal22 + pArg1->n04 + 1;
            pArg2->a60[1] = nLocal23 + pArg1->n04 + 1;
            pArg2->a60[2] = nLocal21 + pArg1->n04 + 1;
            pArg2->a30[0] = bcVecSet(fLocal50, fLocal49, fLocal43, 0.0f);
            pArg2->a30[1] = bcVecSet(fLocal48, fLocal51, fLocal41, 0.0f);
            pArg2->a30[2] = bcVecSet(fLocal44, fLocal45, fLocal32, 0.0f);
            pArg2->a6C[0] = pArg1->n04 * nLocal10 + nLocal5 + pArg1->n04 + 1;
            pArg2->a6C[1] = pArg1->n04 * nLocal4 + nLocal11 + pArg1->n04 + 1;
            pArg2->a6C[2] = pArg1->n04 * nLocal2 + nLocal3 + pArg1->n04 + 1;
        }
    }
    pArg2->a78[0] = 1;
    pArg2->a78[1] = 1;
    pArg2->a78[2] = 1;
    BC_ASSERT_TEXT(pArg2->a6C[0] >= 0, "triangle->m_wingIndices[0] >= 0");
    BC_ASSERT_TEXT(pArg2->a6C[1] >= 0, "triangle->m_wingIndices[1] >= 0");
    BC_ASSERT_TEXT(pArg2->a6C[2] >= 0, "triangle->m_wingIndices[2] >= 0");
    pArg2->n7C = nArg3;
    pArg2->n80 = ((Object_1418C4AE0_3*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal3].n04;
    if (pArg1->p20)
    {
        pArg2->n82 = ((unsigned short (*)(void*, int, unsigned char))pArg1->p20)(pArg1, nArg3, ((Object_1418C4AE0_3*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal3].n06);
        return;
    }
    pArg2->n82 = pArg1->n10;
}
