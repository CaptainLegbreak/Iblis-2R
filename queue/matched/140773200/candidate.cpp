#include <intrin.h>
#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)

inline void* Alloc_140773200(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

inline unsigned int Log2_140773200(unsigned int nValue)
{
    unsigned long nIndex;
    if (!_BitScanReverse(&nIndex, nValue))
        nIndex = 0xFFFFFFFF;
    return nIndex;
}

inline unsigned int NextPowerOfTwo_140773200(unsigned int nValue)
{
    if (!(nValue & (nValue - 1)))
        return nValue;
    bool bNonZero = nValue + 1 != 0;
    return (unsigned int)bNonZero << (Log2_140773200(nValue) + 1);
}

struct Shared_140773200
{
    void* pVtbl;
    long volatile nRefs;                // 0x08
};

// A 0x28-byte element: a shared reference and plain data.
struct Element_140773200
{
#pragma pack(push, 1)
    struct Data
    {
        unsigned long long aData[2];    // 0x08
        unsigned long long nData18;     // 0x18
        unsigned char nData20;          // 0x20
    };
#pragma pack(pop)

    Shared_140773200* pShared;          // 0x00
    Data tData;                         // 0x08
    char aPad21[7];

    Element_140773200(const Element_140773200& tOther)
        : pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
        tData = tOther.tData;
    }
};

struct RefObject_000000014152B940;
extern RefObject_000000014152B940* g_0000000141C48FA8;   // 0x0000000141C48FA8

struct Array_140773200
{
    Element_140773200* pData;           // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nUnknown0C;            // 0x0C

    Array_140773200(unsigned int nCount);
};

// Allocates room for nCount elements rounded up to a power of two and fills it with the default element.
// 0x0000000140773200
Array_140773200::Array_140773200(unsigned int nRequested)
{
    pData = nullptr;
    nCount = 0;
    nUnknown0C = 0;
    if (nRequested)
    {
        unsigned int nSize = NextPowerOfTwo_140773200(nRequested);
        unsigned long long nBytes = (unsigned long long)nSize * sizeof(Element_140773200);
        if (nBytes)
        {
            pData = (Element_140773200*)Alloc_140773200(nBytes, 0x10);
            if (pData)
            {
                nCount = nSize;
                for (unsigned long long i = 0; i < nSize; ++i)
                {
                    Element_140773200* pElement = pData + i;
                    if (pElement)
                        new (pElement) Element_140773200((*(Element_140773200*)&g_0000000141C48FA8));
                }
            }
        }
    }
}
