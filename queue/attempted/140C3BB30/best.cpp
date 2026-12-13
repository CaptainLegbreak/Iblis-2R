extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140C3BB30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;   // 0x08
    volatile long nWeaks;   // 0x0C

    void Decref()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            if (_InterlockedDecrement(&nWeaks) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct Object_140C3BB30
{
    void* pShared;   // 0x00
    RefCount_140C3BB30* pRep;   // 0x08
    char pad10[0x20 - 0x10];
    void* pBuffer;   // 0x20
    char pad28[0x30 - 0x28];
    long long nBufferHandle;   // 0x30
    char pad38[0x50 - 0x38];
    bool bActive;   // 0x50
};

// Marks the object inactive, frees its buffer through the allocator when the handle is valid, then drops the shared reference.
// 0x0000000140C3BB30
void sub_0000000140C3BB30(Object_140C3BB30* pThis)
{
    pThis->bActive = false;
    if (pThis->nBufferHandle >= 0)
    {
        void* pBuffer = pThis->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
    if (pThis->pRep)
    {
        pThis->pRep->Decref();
    }
}
