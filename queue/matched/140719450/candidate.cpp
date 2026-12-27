// The Debug build's source for this function (Iblis-2R-Debug 0x1418C42D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <xmmintrin.h>
#include "intrin.h"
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
struct Object_1418C42D0;
struct Object_1418C42D0_1;
struct Object_1418C42D0_2;
struct Object_1418C42D0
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
struct Object_1418C42D0_1
{
    float f00;                          // 0x00
    char _unk0x04[0x2];
    unsigned char n06;                  // 0x06
    char _unk0x07[0x1];
};
struct Object_1418C42D0_2
{
    char _unk0x00[0x80];
    unsigned short n80;                 // 0x80
    unsigned short n82;                 // 0x82
};

static __forceinline __m128 bcVecSet(float a0, float a1, float a2, float a3) { auto r_ = dbg_1408A7690::bcVecSet(a0, a1, a2, a3); return *(__m128*)&r_; }

// 0x0000000140719450
void sub_0000000140719450(Object_1418C42D0* pArg1, Object_1418C42D0_2* pArg2, int nArg3)
{
    BC_ASSERT_TEXT(nArg3 >= 0 && nArg3 < pArg1->n0C, "0 <= index && index < m_triangleCount");
    BC_ASSERT_TEXT(pArg1->n00 >= 2 && pArg1->n04 >= 2, "m_countX >= 2 && m_countY >= 2");
    int nLocal1 = nArg3 >> 1;
    int nLocal2 = nLocal1 / (pArg1->n04 - 1);
    int nLocal3 = nLocal1 - nLocal2 * (pArg1->n04 - 1);
    int nLocal4 = nLocal2 + 1;
    int nLocal5 = nLocal3 + 1;
    float fLocal6 = ((Object_1418C42D0_1*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal3].f00;
    float fLocal7 = ((Object_1418C42D0_1*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal5].f00;
    float fLocal8 = ((Object_1418C42D0_1*)pArg1->p18)[pArg1->n04 * nLocal4 + nLocal3].f00;
    float fLocal9 = ((Object_1418C42D0_1*)pArg1->p18)[pArg1->n04 * nLocal4 + nLocal5].f00;
    float fLocal10 = (float)nLocal2 * pArg1->f08;
    float fLocal11 = (float)nLocal3 * pArg1->f08;
    float fLocal12 = fLocal10 + pArg1->f08;
    float fLocal13 = fLocal11 + pArg1->f08;
    struct Cell_140719450 { float f00; unsigned short n04; unsigned char n06; unsigned char n07; }; Cell_140719450 pLocal14 = ((Cell_140719450*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal3];
    int nLocal15 = pLocal14.n07;
    if (nLocal15 == 4)
    {
        BC_ASSERT_TEXT(false, "false");
        return;
    }
    pArg2->n80 = pLocal14.n04;
    if (pArg1->p20)
    {
        pArg2->n82 = ((unsigned short (*)(void*, int, unsigned char))pArg1->p20)(pArg1, nArg3, ((Object_1418C42D0_1*)pArg1->p18)[pArg1->n04 * nLocal2 + nLocal3].n06);
    }
    else
    {
        pArg2->n82 = pArg1->n10;
    }
    bool nLocal16;
    if (!nLocal15)
    {
        nLocal16 = (nLocal2 & 1) == (nLocal3 & 1);
    }
    else
    {
        if (nLocal15 == 1)
        {
            nLocal16 = 1;
        }
        else
        {
            BC_ASSERT_TEXT(nLocal15 == 2, "cellType == dmCellType::e_negativeDiagonal");
            nLocal16 = 0;
        }
    }
    if (nLocal16)
    {
        if (!(nArg3 & 1))
        {
            ((__m128*)pArg2)[0] = bcVecSet(fLocal10, fLocal11, fLocal6, 0.0f);
            ((__m128*)pArg2)[1] = bcVecSet(fLocal12, fLocal11, fLocal8, 0.0f);
            ((__m128*)pArg2)[2] = bcVecSet(fLocal12, fLocal13, fLocal9, 0.0f);
        }
        else
        {
            ((__m128*)pArg2)[0] = bcVecSet(fLocal10, fLocal11, fLocal6, 0.0f);
            ((__m128*)pArg2)[1] = bcVecSet(fLocal12, fLocal13, fLocal9, 0.0f);
            ((__m128*)pArg2)[2] = bcVecSet(fLocal10, fLocal13, fLocal7, 0.0f);
        }
        return;
    }
    if (!(nArg3 & 1))
    {
        ((__m128*)pArg2)[0] = bcVecSet(fLocal10, fLocal11, fLocal6, 0.0f);
        ((__m128*)pArg2)[1] = bcVecSet(fLocal12, fLocal11, fLocal8, 0.0f);
        ((__m128*)pArg2)[2] = bcVecSet(fLocal10, fLocal13, fLocal7, 0.0f);
        return;
    }
    ((__m128*)pArg2)[0] = bcVecSet(fLocal12, fLocal11, fLocal8, 0.0f);
    ((__m128*)pArg2)[1] = bcVecSet(fLocal12, fLocal13, fLocal9, 0.0f);
    ((__m128*)pArg2)[2] = bcVecSet(fLocal10, fLocal13, fLocal7, 0.0f);
}
