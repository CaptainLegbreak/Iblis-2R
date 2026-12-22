#include <atomic>

typedef void (*Free_00000001407F08C0)(void* pMemory, int nFlags);
extern Free_00000001407F08C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Pool_140EFEE40
{
    virtual void Destroy(int nFlags);       // 0x00
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Signal(int nValue);        // 0x28

    std::atomic<int> nRefs;                 // 0x08
};

struct Item_140EFEE40
{
    virtual void Slot0();
    virtual void Release();                 // 0x08

    std::atomic<int> nRefs;                 // 0x08
};

struct PoolRef_140EFEE40
{
    Pool_140EFEE40* p;

    PoolRef_140EFEE40(Pool_140EFEE40* pPool) : p(pPool)
    {
        if (p)
            ++p->nRefs;
    }
    ~PoolRef_140EFEE40()
    {
        if (p && p->nRefs-- == 1)
        {
            struct { Pool_140EFEE40* p; } tOld;   // non-original: a one-member struct decides the register
            tOld.p = p;
            tOld.p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(tOld.p, 0);
            else
                sub_00000001407E3030(tOld.p, 0);
        }
    }
};

struct Span_140EFEE40
{
    Item_140EFEE40** pItems;                // 0x00
    unsigned int nCount;                    // 0x08
};
void sub_0000000140F0A160(PoolRef_140EFEE40* pPool, int nValue, Span_140EFEE40* pSpan);   // 0x0000000140F0A160

struct Batch_140EFEE40
{
    Pool_140EFEE40* pPool;                  // 0x00
    unsigned int nFlags;                    // 0x08
    unsigned int nCount;                    // 0x0C
    char aItems[1];                         // 0x10

    Item_140EFEE40** Items() { return (Item_140EFEE40**)(((unsigned long long)this + 0x17) & ~7ull); }
};

// Hands the batch's items back to their pool, drops this batch's reference on each, and tells the pool when the batch
// held any or was marked for it.
// 0x0000000140EFEE40
void sub_0000000140EFEE40(Batch_140EFEE40* pBatch)
{
    const unsigned int nCount = pBatch->nCount;
    if (nCount)
    {
        Item_140EFEE40** pItems = pBatch->Items();
        {
            Span_140EFEE40 tSpan = { pItems, nCount };
            PoolRef_140EFEE40 tPool(pBatch->pPool);
            sub_0000000140F0A160(&tPool, 0, &tSpan);
        }
        unsigned int& nBits = pBatch->nFlags;
        nBits |= 0x80000000;
        const unsigned int n = pBatch->nCount;
        pItems += n;
        for (long long i = -(int)n; i < 0; ++i)
        {
            Item_140EFEE40* pItem = pItems[i];
            if (pItem && pItem->nRefs-- == 1)
                pItem->Release();
        }
        pBatch->nCount = 0;
    }
    const unsigned int nFlags = pBatch->nFlags;
    if (!(nFlags & 1) && (nCount || (nFlags & 0x80000002) == 0x80000002))
        pBatch->pPool->Signal(0);
}
