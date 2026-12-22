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
    Unk140950E60Quat tValue;                // 0x120
    char aRest[0x1F8 - 0x130];
};

struct __declspec(align(16)) Span_1410355B0
{
    Entry_1410355B0* pData;
    unsigned int nCount;

    __forceinline Span_1410355B0() : pData(nullptr), nCount(0) {}
    __forceinline Span_1410355B0(Entry_1410355B0* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_1410355B0
{
    char aPad[0x2B0];
    struct
    {
        Entry_1410355B0* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_1410355B0
{
    void* pUnused;
    Owner_1410355B0* pOwner;                // 0x08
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
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_1410355B0 GetEntries_1410355B0(Handle_1410355B0* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_1410355B0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_1410355B0();
}

// Fills each output quaternion from the entry its index names, or with the default; repeats reuse the last one.
// 0x00000001410355B0
void sub_00000001410355B0(Out_1410355B0* pOut, Index_1410355B0* pIndex, Handle_1410355B0* pHandle)
{
    Span_1410355B0 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_1410355B0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    Unk140950E60Quat* pTo = pOut->pData;
    Unk140950E60Quat* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    unsigned int nLast = nEntries;
    __m128 vValue = _mm_load_ps(&g_0000000141D38130.x);
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        if (n != nLast)
        {
            const Unk140950E60Quat* pEntry = &tSpan.pData[n].tValue;
            nLast = n;
            const Unk140950E60Quat* pValue = n < nEntries ? pEntry : &g_0000000141D38130;
            vValue = _mm_loadu_ps(&pValue->x);
        }
        *(__m128*)pTo = vValue;
        ++pTo;
        pFrom += pIndex->nStride;
    }
}

