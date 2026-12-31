#include <string.h>

// A run of values that lie nStride bytes apart.
struct Span_140F54200
{
    char* pData;                                // 0x00
    unsigned int nCount;                        // 0x08
    unsigned int nStride;                       // 0x0C

    Span_140F54200 Part(unsigned int nFirst, unsigned int nSize) const { return { pData + nFirst * nStride, nSize, nStride }; }
    void Clear(unsigned int nFirst, unsigned int nSize) const
    {
        unsigned int nBytes = nSize * nStride;
        memset(pData + nFirst * nStride, 0, nBytes > 4u ? nBytes : 4u);
    }
};
// What answers for one kind: fills the results for a run and says whether it could.
struct Entry
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Evaluate(const Span_140F54200& tIn, const Span_140F54200& tOut);
};
struct Provider
{
    virtual void Slot0();
    virtual Entry* Fallback();

    char aUnknown08[0x20];
    unsigned int nKind;                         // 0x28
};
Entry* sub_0000000140F56250(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140F56250
struct Ids_140F54200
{
    char aUnknown00[8];
    void* pContext;                             // 0x08
    char aUnknown10[8];
    const unsigned int* pIds;                   // 0x18
};
struct Batch_140F54200
{
    void* p00;                                  // 0x00
    const Ids_140F54200* pIds;                         // 0x08
};
extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60

// Evaluates a batch: consecutive values with the same entry go to it as one run, and a run without an entry is cleared.
// 0x0000000140F54200
void sub_0000000140F54200(const Span_140F54200& tOut, Provider* pProvider, const Span_140F54200& tIn, const Batch_140F54200& tBatch)
{
    const unsigned int nKind = pProvider->nKind;
    const Ids_140F54200* const pBatch = tBatch.pIds;
    if (nKind != g_0000000141C48F60)
    {
        const unsigned int nCount = tOut.nCount;
        void* const pContext = pBatch->pContext;
        const unsigned int* const pIds = pBatch->pIds;
        unsigned int nId = pIds[0];
        unsigned int nFirst = 0;
        Entry* pEntry = sub_0000000140F56250(pProvider, pContext, nId, nKind);
        for (unsigned int i = 1; i < nCount; ++i)
        {
            const unsigned int nNext = pIds[i];
            if (nNext == nId)
                continue;
            Entry* const pNext = sub_0000000140F56250(pProvider, pContext, nNext, nKind);
            if (pNext != pEntry)
            {
                const unsigned int nSize = i - nFirst;
                if (!pEntry || !pEntry->Evaluate(tIn.Part(nFirst, nSize), tOut.Part(nFirst, nSize)))
                    tOut.Clear(nFirst, nSize);
                pEntry = pNext;
                nFirst = i;
            }
            nId = nNext;
        }
        if (nFirst != nCount)
        {
            const unsigned int nSize = nCount - nFirst;
            if (!pEntry || !pEntry->Evaluate(tIn.Part(nFirst, nSize), tOut.Part(nFirst, nSize)))
                tOut.Clear(nFirst, nSize);
        }
    }
    else
    {
        Entry* const pEntry = pProvider->Fallback();
        const unsigned int nCount = tOut.nCount;
        if (!pEntry || !pEntry->Evaluate(tIn.Part(0, nCount), tOut.Part(0, nCount)))
            tOut.Clear(0, nCount);
    }
}
