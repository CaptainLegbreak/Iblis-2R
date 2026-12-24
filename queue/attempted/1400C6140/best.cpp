#include <atomic>

// The blob: a count, then that many { key, offset } entries sorted by key, then the data the offsets point into.
struct BlobEntry_1400C6140
{
    unsigned int nKey;
    unsigned int nOffset;
};

extern unsigned int* g_0000000141D22DB8;          // 0x0000000141D22DB8
extern unsigned long long g_0000000141D22DC0;     // 0x0000000141D22DC0
extern std::atomic<int> g_0000000141D22DC8;       // 0x0000000141D22DC8

struct Span_1400C6140
{
    const char* pData;
    unsigned long long nSize;
};

inline unsigned int BlobSize_1400C6140()
{
    return (unsigned int)g_0000000141D22DC0;
}

inline bool BlobLoaded_1400C6140()
{
    return g_0000000141D22DC8.load() == 3 && BlobSize_1400C6140() != 0;
}

inline unsigned int BlobCount_1400C6140()
{
    return BlobLoaded_1400C6140() ? *g_0000000141D22DB8 : 0;
}

inline const BlobEntry_1400C6140* BlobFind_1400C6140(const BlobEntry_1400C6140* pFirst, const BlobEntry_1400C6140* pLast, unsigned int nKey)
{
    while (pFirst != pLast)
    {
        const BlobEntry_1400C6140* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else if (pMid->nKey == nKey)
            return pMid;
        else
            pLast = pMid;
    }
    return pFirst;
}

struct BlobTable_1400C6140
{
    Span_1400C6140 Find(unsigned int nKey);
};

// Returns the data stored under the key in the loaded blob, or an empty span.
// 0x00000001400C6140
Span_1400C6140 BlobTable_1400C6140::Find(unsigned int nKey)
{
    if (BlobCount_1400C6140())
    {
        const BlobEntry_1400C6140* pFirst = reinterpret_cast<const BlobEntry_1400C6140*>(g_0000000141D22DB8 + 1);
        unsigned int nCount = BlobCount_1400C6140();
        if (nCount)
        {
            const BlobEntry_1400C6140* pEnd = pFirst + nCount;
            const BlobEntry_1400C6140* pEntry = BlobFind_1400C6140(pFirst, pEnd, nKey);
            if (pEntry != pEnd && pEntry->nKey == nKey)
            {
                unsigned int nOffset = pEntry->nOffset;
                const BlobEntry_1400C6140* pNext = pEntry + 1;
                unsigned int nEnd = pNext != pEnd ? pNext->nOffset : BlobSize_1400C6140();
                Span_1400C6140 tSpan = { reinterpret_cast<const char*>(g_0000000141D22DB8) + nOffset, nEnd - nOffset };
                return tSpan;
            }
        }
    }
    Span_1400C6140 tEmpty = { nullptr, 0 };
    return tEmpty;
}
