#include <atomic>

// The blob: a count, then that many { key, offset } entries sorted by key, then the data the offsets point into.
struct BlobEntry_1400DD940
{
    unsigned int nKey;
    unsigned int nOffset;
};

extern unsigned int* g_0000000141E11FF8;          // 0x0000000141E11FF8
extern unsigned long long g_0000000141E12000;     // 0x0000000141E12000
extern std::atomic<int> g_0000000141E12008;       // 0x0000000141E12008

struct Span_1400DD940
{
    const char* pData;
    unsigned long long nSize;
};

inline unsigned int BlobSize_1400DD940()
{
    return (unsigned int)g_0000000141E12000;
}

inline bool BlobLoaded_1400DD940()
{
    return g_0000000141E12008.load() == 3 && BlobSize_1400DD940() != 0;
}

inline unsigned int BlobCount_1400DD940()
{
    return BlobLoaded_1400DD940() ? *g_0000000141E11FF8 : 0;
}

inline const BlobEntry_1400DD940* BlobFind_1400DD940(const BlobEntry_1400DD940* pFirst, const BlobEntry_1400DD940* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        const BlobEntry_1400DD940* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else if (pMid->nKey == nKey)
            return pMid;
        else
            pLast = pMid;
    }
    return pFirst;
}

struct BlobTable_1400DD940
{
    Span_1400DD940 Find(unsigned int nKey);
};

// Returns the data stored under the key in the loaded blob, or an empty span.
// 0x00000001400DD940
Span_1400DD940 BlobTable_1400DD940::Find(unsigned int nKey)
{
    if (BlobCount_1400DD940())
    {
        const BlobEntry_1400DD940* pFirst = reinterpret_cast<const BlobEntry_1400DD940*>(g_0000000141E11FF8 + 1);
        unsigned int nCount = BlobCount_1400DD940();
        if (nCount)
        {
            const BlobEntry_1400DD940* pEnd = pFirst + nCount;
            const BlobEntry_1400DD940* pEntry = BlobFind_1400DD940(pFirst, pEnd, nKey);
            if (pEntry != pEnd && pEntry->nKey == nKey)
            {
                unsigned int nOffset = pEntry->nOffset;
                const BlobEntry_1400DD940* pNext = pEntry + 1;
                unsigned int nEnd = pNext != pEnd ? pNext->nOffset : BlobSize_1400DD940();
                Span_1400DD940 tSpan = { reinterpret_cast<const char*>(g_0000000141E11FF8) + nOffset, nEnd - nOffset };
                return tSpan;
            }
        }
    }
    Span_1400DD940 tEmpty = { nullptr, 0 };
    return tEmpty;
}
