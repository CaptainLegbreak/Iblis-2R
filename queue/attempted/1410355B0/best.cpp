#include <xmmintrin.h>
struct Unk140950E60Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Entry_1410355B0
{
    char aPad[0x120];
    Unk140950E60Quat tValue;            // 0x120
    char aRest[0x1F8 - 0x130];
};

struct __declspec(align(16)) Span_1410355B0
{
    Entry_1410355B0* pData;
    unsigned int nCount;
};

struct OwnerSpan_1410355B0
{
    Entry_1410355B0* pData;
    unsigned int nCount;
};

struct Owner_1410355B0
{
    char aPad[0x2B0];
    OwnerSpan_1410355B0 tEntries;       // 0x2B0
};

struct Handle_1410355B0
{
    void* pUnused;
    Owner_1410355B0* pOwner;            // 0x08
};

struct Out_1410355B0
{
    Unk140950E60Quat* pData;
    unsigned int nCount;
};

struct Index_1410355B0
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;               // 0x0C
};

inline Span_1410355B0 GetEntries_1410355B0(Handle_1410355B0* pHandle)
{
    Span_1410355B0 tSpan;
    tSpan.pData = nullptr;
    tSpan.nCount = 0;
    if (pHandle && pHandle->pOwner)
    {
        tSpan.pData = pHandle->pOwner->tEntries.pData;
        tSpan.nCount = pHandle->pOwner->tEntries.nCount;
    }
    return tSpan;
}

// Fills each output quaternion from the entry its index names, reusing the last one for repeats.
// 0x00000001410355B0
void sub_00000001410355B0(Out_1410355B0* pOut, Index_1410355B0* pIndex, Handle_1410355B0* pHandle)
{
    Span_1410355B0 tEntries;
    tEntries.pData = nullptr;
    tEntries.nCount = 0;
    if (pHandle && pHandle->pOwner)
    {
        Span_1410355B0 tTmp;
        tTmp.pData = pHandle->pOwner->tEntries.pData;
        tTmp.nCount = pHandle->pOwner->tEntries.nCount;
        tEntries = tTmp;
    }
    unsigned int nLast = tEntries.nCount;
    const unsigned char* pSrc = pIndex->pData;
    __m128 vCur = _mm_load_ps(&g_0000000141D38130.x);
    Unk140950E60Quat* pEnd = pOut->pData + pOut->nCount;
    for (Unk140950E60Quat* p = pOut->pData; p < pEnd; ++p)
    {
        unsigned int nIdx = *(const unsigned int*)pSrc;
        if (nIdx != nLast)
        {
            const Unk140950E60Quat* pEntry = &tEntries.pData[nIdx].tValue;
            nLast = nIdx;
            const Unk140950E60Quat* pValue = nIdx < tEntries.nCount ? pEntry : &g_0000000141D38130;
            vCur = _mm_loadu_ps(&pValue->x);
        }
        _mm_storeu_ps(&p->x, vCur);
        pSrc += pIndex->nStride;
    }
}
