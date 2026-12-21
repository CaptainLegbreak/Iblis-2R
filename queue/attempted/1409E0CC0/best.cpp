extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef long long FT_Int64;
typedef unsigned long long FT_UInt64;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftrealloc.h"
#define FT_REALLOC(ptr, cursz, newsz) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, 1, (FT_Long)(cursz), (FT_Long)(newsz), (ptr), &error))

#define FT_MOVE_SIGN(x_unsigned, x, s) \
    do                                   \
    {                                    \
        if (x < 0)                       \
        {                                \
            x_unsigned = 0U - (x_unsigned); \
            s = -s;                      \
        }                                \
    } while (0)

#define NEG_LONG(a) (FT_Long)(0UL - (FT_ULong)(a))

// FreeType FT_DivFix (ftcalc.c, 64-bit path)
static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;

    FT_MOVE_SIGN(a, a_, s);
    FT_MOVE_SIGN(b, b_, s);

    q = b > 0 ? ((a << 16) + (b >> 1)) / b : 0x7FFFFFFFUL;

    q_ = (FT_Long)q;

    return s < 0 ? NEG_LONG(q_) : q_;
}
// FreeType FT_MulFix (ftcalc.c, 64-bit path)
static inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

// FreeType CFF_AxisCoords
struct CFF_AxisCoords_FT
{
    FT_Fixed startCoord;                    // 0x00
    FT_Fixed peakCoord;                     // 0x04
    FT_Fixed endCoord;                      // 0x08
};
// FreeType CFF_VarRegion
struct CFF_VarRegion_FT
{
    CFF_AxisCoords_FT* axisList;            // 0x00
};
// FreeType CFF_VarData
struct CFF_VarData_FT
{
    FT_UInt regionIdxCount;                 // 0x00
    FT_UInt* regionIndices;                 // 0x08
};
// FreeType CFF_VStoreRec
struct CFF_VStoreRec_FT
{
    FT_UInt dataCount;                      // 0x00
    CFF_VarData_FT* varData;                // 0x08
    FT_UShort axisCount;                    // 0x10
    FT_UInt regionCount;                    // 0x14
    CFF_VarRegion_FT* varRegionList;        // 0x18
};
typedef CFF_VStoreRec_FT* CFF_VStore;
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_VS_FT
{
    void* library;                          // 0x0000
    void* stream;                           // 0x0008
    FT_Memory memory;                       // 0x0010
    char unk0x0018[0x1118 - 0x18];
    CFF_VStoreRec_FT vstore;                // 0x1118
};
// FreeType CFF_BlendRec
struct CFF_BlendRec_FT
{
    FT_Bool builtBV;                        // 0x00
    FT_Bool usedBV;                         // 0x01
    CFF_FontRec_VS_FT* font;                // 0x08
    FT_UInt lastVsindex;                    // 0x10
    FT_UInt lenNDV;                         // 0x14
    FT_Fixed* lastNDV;                      // 0x18
    FT_UInt lenBV;                          // 0x20
    FT_Int32* BV;                           // 0x28
};
typedef CFF_BlendRec_FT* CFF_Blend;

#define FT_FIXED_ONE ((FT_Fixed)0x10000)

// FreeType cff_blend_build_vector (cffload.c)
// 0x00000001409E0CC0
FT_Error sub_00000001409E0CC0(CFF_Blend blend, FT_UInt vsindex, FT_UInt lenNDV, FT_Fixed* NDV)
{
    FT_Error error = 0;
    FT_Memory memory = blend->font->memory;

    FT_UInt len;
    CFF_VStore vs;
    CFF_VarData_FT* varData;
    FT_UInt master;

    blend->builtBV = 0;

    vs = &blend->font->vstore;

    if (lenNDV != 0 && lenNDV != vs->axisCount)
    {
        error = 3;
        goto Exit;
    }

    if (vsindex >= vs->dataCount)
    {
        error = 3;
        goto Exit;
    }

    varData = &vs->varData[vsindex];

    len = varData->regionIdxCount + 1;
    if (FT_REALLOC(blend->BV, blend->lenBV * sizeof(*blend->BV), len * sizeof(*blend->BV)))
        goto Exit;

    blend->lenBV = len;

    for (master = 0; master < len; master++)
    {
        FT_UInt j;
        FT_UInt idx;
        CFF_VarRegion_FT* varRegion;

        if (master == 0)
        {
            blend->BV[master] = FT_FIXED_ONE;
            continue;
        }

        idx = varData->regionIndices[master - 1];
        varRegion = &vs->varRegionList[idx];

        if (idx >= vs->regionCount)
        {
            error = 3;
            goto Exit;
        }

        if (!lenNDV)
        {
            blend->BV[master] = 0;
            continue;
        }

        blend->BV[master] = FT_FIXED_ONE;

        for (j = 0; j < lenNDV; j++)
        {
            CFF_AxisCoords_FT* axis = &varRegion->axisList[j];
            FT_Fixed axisScalar;

            if (axis->startCoord > axis->peakCoord || axis->peakCoord > axis->endCoord)
                axisScalar = FT_FIXED_ONE;
            else if (axis->startCoord < 0 && axis->endCoord > 0 && axis->peakCoord != 0)
                axisScalar = FT_FIXED_ONE;
            else if (axis->peakCoord == 0)
                axisScalar = FT_FIXED_ONE;
            else if (NDV[j] < axis->startCoord || NDV[j] > axis->endCoord)
                axisScalar = 0;
            else
            {
                if (NDV[j] == axis->peakCoord)
                    axisScalar = FT_FIXED_ONE;
                else if (NDV[j] < axis->peakCoord)
                    axisScalar = FT_DivFix(NDV[j] - axis->startCoord, axis->peakCoord - axis->startCoord);
                else
                    axisScalar = FT_DivFix(axis->endCoord - NDV[j], axis->endCoord - axis->peakCoord);
            }

            blend->BV[master] = FT_MulFix(blend->BV[master], axisScalar);
        }
    }

    blend->lastVsindex = vsindex;

    if (lenNDV != 0)
    {
        if (FT_REALLOC(blend->lastNDV, blend->lenNDV * sizeof(*NDV), lenNDV * sizeof(*NDV)))
            goto Exit;

        memcpy(blend->lastNDV, NDV, lenNDV * sizeof(*NDV));
    }

    blend->lenNDV = lenNDV;
    blend->builtBV = 1;

Exit:
    return error;
}
