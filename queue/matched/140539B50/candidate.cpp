extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_0000000140539B50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnknown;
    volatile long nRefCount;
};

struct Object_0000000140539B50
{
    void* pUnknown;
    char* pData;
    long long nLength;
    long long nCapacity;
    char unk0x20[0xC8 - 0x20];
    Shared_0000000140539B50* pShared;
};

// 0x0000000140539B50
Object_0000000140539B50* sub_0000000140539B50(Object_0000000140539B50* pObject)
{
    Shared_0000000140539B50* pShared = pObject->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        pShared->Destroy();
    if (pObject->nCapacity >= 0)
    {
        char* pMemory = pObject->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    return pObject;
}
