#include <xmmintrin.h>
struct Unk1408DF570Quat
{
    float x, y, z, w;
};
typedef __declspec(align(16)) Unk1408DF570Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141C48F50;   // 0x0000000141C48F50

struct Entry_140FB12E0
{
    char aPad[0x120];
    Unk1408DF570Quat tValue;                // 0x120
    char aRest[0x1F8 - 0x130];
};

struct __declspec(align(16)) Span_140FB12E0
{
    Entry_140FB12E0* pData;
    unsigned int nCount;

    __forceinline Span_140FB12E0() : pData(nullptr), nCount(0) {}
    __forceinline Span_140FB12E0(Entry_140FB12E0* p, unsigned int n) : pData(p), nCount(n) {}
};

struct Owner_140FB12E0
{
    char aPad[0x2B0];
    struct
    {
        Entry_140FB12E0* pData;
        unsigned int nCount;
    } tEntries;                             // 0x2B0
};

struct Handle_140FB12E0
{
    void* pUnused;
    Owner_140FB12E0* pOwner;                // 0x08
};

struct Out_140FB12E0
{
    Unk1408DF570Quat* pData;
    unsigned int nCount;
};

struct Index_140FB12E0
{
    const unsigned char* pData;
    unsigned int nUnused;
    unsigned int nStride;                   // 0x0C
};

__forceinline Span_140FB12E0 GetEntries_140FB12E0(Handle_140FB12E0* pHandle)
{
    if (pHandle && pHandle->pOwner)
        return Span_140FB12E0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    return Span_140FB12E0();
}

// Fills each output quaternion from the entry its index names, or with the default; repeats reuse the last one.
// 0x0000000140FB12E0
void sub_0000000140FB12E0(Out_140FB12E0* pOut, Index_140FB12E0* pIndex, Handle_140FB12E0* pHandle)
{
    Span_140FB12E0 tSpan;
    if (pHandle && pHandle->pOwner)
        tSpan = Span_140FB12E0(pHandle->pOwner->tEntries.pData, pHandle->pOwner->tEntries.nCount);
    const unsigned char* pFrom = pIndex->pData;
    Unk1408DF570Quat* pTo = pOut->pData;
    Unk1408DF570Quat* pEnd = pTo + pOut->nCount;
    const unsigned int& nEntries = tSpan.nCount;
    unsigned int nLast = nEntries;
    __m128 vValue = _mm_load_ps(&g_0000000141C48F50.x);
    while (pTo < pEnd)
    {
        unsigned int n = *(const unsigned int*)pFrom;
        if (n != nLast)
        {
            const Unk1408DF570Quat* pEntry = &tSpan.pData[n].tValue;
            nLast = n;
            const Unk1408DF570Quat* pValue = n < nEntries ? pEntry : &g_0000000141C48F50;
            vValue = _mm_loadu_ps(&pValue->x);
        }
        *(__m128*)pTo = vValue;
        ++pTo;
        pFrom += pIndex->nStride;
    }
}

