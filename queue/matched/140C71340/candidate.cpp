// 0x0000000140C71340  releases the shared pointer at +0x340 (control block at +0x348) and clears the count at +0x50

extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140C71340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();         // +0x10
    virtual void DeleteThis();      // +0x18
    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C

    void DecRef()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nWeaksBefore = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nWeaksBefore - 1 == 0)
                DeleteThis();
        }
    }
};

struct Owner_140C71340
{
    char aPad0[0x50];
    int nCount;                     // 0x50
    char aPad54[0x340 - 0x54];
    void* pObject;                  // 0x340
    RefCount_140C71340* pRefCount;  // 0x348
};

// 0x0000000140C71340
void sub_0000000140C71340(Owner_140C71340* pOwner)
{
    RefCount_140C71340* pRefCount = pOwner->pRefCount;
    pOwner->pObject = 0;
    pOwner->pRefCount = 0;
    if (pRefCount)
        pRefCount->DecRef();
    pOwner->nCount = 0;
}
