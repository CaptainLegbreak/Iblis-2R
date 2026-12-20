using U64 = unsigned long long;
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140F0A160;

struct Span_140F0A160
{
    Object_140F0A160** pData;
    unsigned int nCount;
};

struct Sink_140F0A160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release(const Span_140F0A160& tObjects);          // 0x18
    virtual void Slot4();
    virtual void Flush(int nFlags);                         // 0x28
};

struct Context_140F0A160;

struct Object_140F0A160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(Context_140F0A160* pContext);     // 0x10
    char aUnknown08[0x20];
    bool bOwnDestroy;                                       // 0x28
    char aUnknown29[3];
    long volatile nRefCount;                                // 0x2C
};

struct ObjectList_140F0A160
{
    Object_140F0A160** pData;
    unsigned int nSize;
};

struct Owner_140F0A160
{
    Sink_140F0A160* pSink;
};

// Up to 64 object pointers kept on the stack.
struct Batch_140F0A160
{
    unsigned int nCount;
    char aStorage[64 * sizeof(void*) + 7];

    Object_140F0A160** Data() { return (Object_140F0A160**)(((U64)aStorage + 7) & ~7ull); }
    Span_140F0A160 View() { Span_140F0A160 tView; tView.pData = Data(); tView.nCount = nCount; return tView; }
};

inline void* operator new(U64, void* pWhere) { return pWhere; }

// Drops one reference from each listed object. Objects that reach zero either destroy themselves with the
// context or are handed to the sink in batches of 64.
// 0x0000000140F0A160
void sub_0000000140F0A160(Owner_140F0A160* pOwner, Context_140F0A160* pContext, ObjectList_140F0A160* pObjects)
{
    Batch_140F0A160 tBatch;
    tBatch.nCount = 0;
    bool bPending = false;
    for (unsigned int i = 0; i < pObjects->nSize; ++i)
    {
        Object_140F0A160* pObject = pObjects->pData[i];
        if (!pObject || (pObject->nRefCount & 0xC0000000) || _InterlockedExchangeAdd(&pObject->nRefCount, -1) != 1)
            continue;
        if (pObjects->pData[i]->bOwnDestroy && pContext)
        {
            if (tBatch.nCount)
            {
                pOwner->pSink->Release(tBatch.View());
                tBatch.nCount = 0;
                pOwner->pSink->Flush(0);
                bPending = false;
            }
            pObjects->pData[i]->Destroy(pContext);
        }
        else
        {
            Object_140F0A160** pData = tBatch.Data();
            if (tBatch.nCount == 64)
            {
                pOwner->pSink->Release(Span_140F0A160{ pData, 64 });
                tBatch.nCount = 0;
            }
            new (&pData[tBatch.nCount++]) Object_140F0A160*(pObjects->pData[i]);
            bPending = true;
        }
    }
    if (tBatch.nCount || bPending)
    {
        pOwner->pSink->Release(tBatch.View());
        pOwner->pSink->Flush(0);
    }
}
