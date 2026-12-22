extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedExchangeAdd)
[[nodiscard]] inline void* __cdecl operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Item_140F0A450;

// A run of items handed to the sink at once.
struct Span_140F0A450
{
    Item_140F0A450** pData;
    unsigned int nCount;
};

struct Item_140F0A450
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pContext);   // 0x10
    char pad08[0x28 - 0x08];
    bool bDeferred;                         // 0x28
    char pad29[3];
    long volatile nRefs;                    // 0x2C
};

struct Sink_140F0A450;
struct SinkVtbl_140F0A450
{
    void* aSlots[3];
    void (*pfnReleaseBatch)(Sink_140F0A450* pSink, Span_140F0A450* pItems);   // 0x18
};
struct Sink_140F0A450
{
    const SinkVtbl_140F0A450* pVtbl;
};
// iblis: differs the sink's vtable is written as a plain struct of function pointers

struct Owner_140F0A450
{
    Sink_140F0A450* pSink;                  // 0x00
};

// Up to 64 items kept on the stack until they are handed on together.
template <class T, unsigned int N>
struct Batch_140F0A450
{
    unsigned int nCount;
    char aStorage[sizeof(T) * N + alignof(T)];

    T* Data() { return (T*)(((unsigned long long)aStorage + alignof(T) - 1) & ~(unsigned long long)(alignof(T) - 1)); }
};

// Drops one reference from each item; the ones that reach zero are released, either at once through the context or
// in batches of 64 through the owner's sink.
// 0x0000000140F0A450
void sub_0000000140F0A450(Owner_140F0A450* pOwner, Span_140F0A450* pItems, void* pContext)
{
    Batch_140F0A450<Item_140F0A450*, 64> tBatch;
    tBatch.nCount = 0;
    for (unsigned int i = 0; i < pItems->nCount; ++i)
    {
        Item_140F0A450* pItem = pItems->pData[i];
        if (!pItem || (pItem->nRefs & 0xC0000000))
            continue;
        if (_InterlockedExchangeAdd(&pItem->nRefs, -1) != 1)
            continue;
        if (pItems->pData[i]->bDeferred && pContext)
        {
            if (tBatch.nCount)
            {
                Span_140F0A450 tSpan = { tBatch.Data(), tBatch.nCount };
                pOwner->pSink->pVtbl->pfnReleaseBatch(pOwner->pSink, &tSpan);
                tBatch.nCount = 0;
            }
            pItems->pData[i]->Release(pContext);
        }
        else
        {
            if (tBatch.nCount == 64)
            {
                Span_140F0A450 tSpan = { tBatch.Data(), 64 };
                pOwner->pSink->pVtbl->pfnReleaseBatch(pOwner->pSink, &tSpan);
                tBatch.nCount = 0;
            }
            new (&tBatch.Data()[tBatch.nCount++]) Item_140F0A450*(pItems->pData[i]);
        }
    }
    if (tBatch.nCount)
    {
        Span_140F0A450 tSpan = { tBatch.Data(), tBatch.nCount };
        pOwner->pSink->pVtbl->pfnReleaseBatch(pOwner->pSink, &tSpan);
    }
}
