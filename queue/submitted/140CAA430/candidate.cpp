extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct SharedObject
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    long long nSize;
    long long nCapacity;
};

static inline void FreeBuffer(Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object_0000000140CAA430
{
    char pad00[0x18];
    Buffer tBuffer;          // +0x18
    char pad30[0x10];
    bool bHasBuffer;         // +0x40
    char pad41[7];
    SharedObject* pShared;   // +0x48
};

// 0x0000000140CAA430
void sub_0000000140CAA430(Object_0000000140CAA430* pThis)
{
    SharedObject* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_00000001407C14D0()->tAllocator.Free(pShared);
    }
    if (pThis->bHasBuffer)
        FreeBuffer(&pThis->tBuffer);
    pThis->bHasBuffer = false;
}
