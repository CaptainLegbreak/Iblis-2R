extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefCount_1413AC510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;        // 0x08
    volatile long nWeaks;       // 0x0C
};

struct Listener_1413AC510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnEvent(void* pFirst, void* pSecond);
};

struct Target_1413AC510
{
    char aUnknown00[0x80];
    Listener_1413AC510* pListener;      // 0x80
    RefCount_1413AC510* pRef;           // 0x88
};

struct Binding_1413AC510
{
    void* pVtbl;                        // 0x00
    Target_1413AC510* pTarget;          // 0x08

    void Invoke(void** ppFirst, void** ppSecond);
};

// 0x00000001413AC510
void Binding_1413AC510::Invoke(void** ppFirst, void** ppSecond)
{
    Target_1413AC510* pT = pTarget;
    void* pSecond = *ppSecond;
    void* pFirst = *ppFirst;
    RefCount_1413AC510* pRef = pT->pRef;
    if (!pRef)
        return;
    long nCount;
    do
    {
        nCount = pRef->nUses;
        if (!nCount)
            return;
    } while (_InterlockedCompareExchange(&pRef->nUses, nCount + 1, nCount) != nCount);
    Listener_1413AC510* pListener = pT->pListener;
    if (pListener)
        pListener->OnEvent(pFirst, pSecond);
    if (_InterlockedExchangeAdd(&pRef->nUses, -1) == 1)
    {
        pRef->Destroy();
        if (_InterlockedDecrement(&pRef->nWeaks) == 0)
            pRef->DeleteThis();
    }
}
