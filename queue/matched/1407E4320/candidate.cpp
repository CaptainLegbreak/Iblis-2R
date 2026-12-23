#include <intrin.h>
#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

inline void* Alloc_1407E4320(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

inline unsigned int Log2_1407E4320(unsigned int nValue)
{
    unsigned long nIndex;
    if (!_BitScanReverse(&nIndex, nValue))
        nIndex = 0xFFFFFFFF;
    return nIndex;
}

inline unsigned int NextPowerOfTwo_1407E4320(unsigned int nValue)
{
    if (!(nValue & (nValue - 1)))
        return nValue;
    bool bNonZero = nValue + 1 != 0;
    return (unsigned int)bNonZero << (Log2_1407E4320(nValue) + 1);
}

struct Shared_1407E4320
{
    void* pVtbl;
    long volatile nRefs;                // 0x08
};

// A 0x28-byte element: a shared reference and plain data.
struct Element_1407E4320
{
#pragma pack(push, 1)
    struct Data
    {
        unsigned long long aData[2];    // 0x08
        unsigned long long nData18;     // 0x18
        unsigned char nData20;          // 0x20
    };
#pragma pack(pop)

    Shared_1407E4320* pShared;          // 0x00
    Data tData;                         // 0x08
    char aPad21[7];

    Element_1407E4320(const Element_1407E4320& tOther)
        : pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
        tData = tOther.tData;
    }
};

struct RefObject_00000001415BA0E0;
extern RefObject_00000001415BA0E0* g_0000000141D38188;   // 0x0000000141D38188
// iblis: differs the whole default element is copied here; the other unit only reads its shared pointer at +0

struct Array_1407E4320
{
    Element_1407E4320* pData;           // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nUnknown0C;            // 0x0C

    Array_1407E4320(unsigned int nCount);
};

// Allocates room for nCount elements rounded up to a power of two and fills it with the default element.
// 0x00000001407E4320
Array_1407E4320::Array_1407E4320(unsigned int nRequested)
{
    pData = nullptr;
    nCount = 0;
    nUnknown0C = 0;
    if (nRequested)
    {
        unsigned int nSize = NextPowerOfTwo_1407E4320(nRequested);
        unsigned long long nBytes = (unsigned long long)nSize * sizeof(Element_1407E4320);
        if (nBytes)
        {
            pData = (Element_1407E4320*)Alloc_1407E4320(nBytes, 0x10);
            if (pData)
            {
                nCount = nSize;
                for (unsigned long long i = 0; i < nSize; ++i)
                {
                    Element_1407E4320* pElement = pData + i;
                    if (pElement)
                        new (pElement) Element_1407E4320((*(Element_1407E4320*)&g_0000000141D38188));
                }
            }
        }
    }
}
