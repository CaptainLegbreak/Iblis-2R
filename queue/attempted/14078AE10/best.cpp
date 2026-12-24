extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// An intrusively counted listener; the last release destroys it through its second slot.
struct Listener_14078AE10
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
    char pad0C[8];
    unsigned char nFlags;                   // 0x14, bit 2: enabled
};

// A deferred call: the listener it belongs to, the context and the function.
struct Pending_14078AE10
{
    Listener_14078AE10* pListener;          // 0x00
    void* pContext;                         // 0x08
    void (*pfnCall)(void* pContext);        // 0x10

    ~Pending_14078AE10()
    {
        Listener_14078AE10* p = pListener;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

// A growable array of deferred calls.
struct PendingArray_14078AE10
{
    Pending_14078AE10* pData;               // 0x58
    unsigned int nCount;                    // 0x60

    void Resize(unsigned int nNewCount)
    {
        unsigned int nOld = nCount;
        Pending_14078AE10* pItems = pData;
        int nDiff = (int)(nNewCount - nOld);
        if (nDiff < 0)
        {
            Pending_14078AE10* p = pItems + (nDiff + (unsigned long long)nOld);
            for (long long n = -(long long)nDiff; n != 0; --n, ++p)
                p->~Pending_14078AE10();
        }
        nCount = nNewCount;
    }
};

struct Dispatcher_14078AE10
{
    char pad0[0x54];
    unsigned int nDepth;                    // 0x54
    PendingArray_14078AE10 tPending;        // 0x58
};

// Ends one level of deferral; at the outermost level runs the calls of enabled listeners, then drops them all.
// 0x000000014078AE10
void sub_000000014078AE10(Dispatcher_14078AE10* pThis)
{
    unsigned int nDepth = pThis->nDepth;
    if (nDepth == 0)
        return;
    pThis->nDepth = nDepth - 1;
    if (pThis->nDepth != 0)
        return;
    pThis->nDepth = nDepth;
    for (unsigned int i = 0; i < pThis->tPending.nCount; ++i)
    {
        Pending_14078AE10* pEntry = &pThis->tPending.pData[i];
        if (static_cast<bool>((pEntry->pListener->nFlags >> 2) & 1))
            pEntry->pfnCall(pEntry->pContext);
    }
    pThis->tPending.Resize(0);
    --pThis->nDepth;
}
