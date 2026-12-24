extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#pragma intrinsic(_InterlockedExchangeAdd16)
#pragma intrinsic(_InterlockedExchangeAdd)

struct SharedObject_1405B0CC0
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator_1405B0CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Global_140750C80
{
    char pad000[0x1A8];
    PoolAllocator_1405B0CC0 tAllocator;      // +0x1A8
};

Global_140750C80* sub_0000000140750C80();   // 0x0000000140750C80

// Intrusive pointer with a 16-bit count; the last owner destroys the object and frees it to the pools.
struct SharedRef_1405B0CC0
{
    SharedObject_1405B0CC0* pShared;

    __forceinline SharedRef_1405B0CC0(const SharedRef_1405B0CC0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    __forceinline ~SharedRef_1405B0CC0() { Release(); }
    __forceinline void Release()
    {
        SharedObject_1405B0CC0* p = pShared;
        if (p && _InterlockedExchangeAdd16(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(p);
        }
        pShared = 0;
    }
};

// std::shared_ptr control block.
struct RefCount_1405B0CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;     // 0x08
    long volatile nWeaks;    // 0x0C
};

struct Resource_1405D3C30
{
    void Release();   // 0x00000001405D3C30
};

struct Component_1405B0CC0
{
    char pad00[0xB0];
    Resource_1405D3C30* pResource;      // 0xB0
    void* pObject;                      // 0xB8
    RefCount_1405B0CC0* pRefCount;      // 0xC0
    SharedRef_1405B0CC0 tShared;        // 0xC8
};

struct Pool_1405B0CC0
{
    void* pVtbl;                        // 0x00
    unsigned int** pSparse;             // 0x08
    char pad10[0x38 - 0x10];
    Component_1405B0CC0* pComponents;   // 0x38
};

struct Registry_1405B0CC0
{
    Pool_1405B0CC0& Assure();   // 0x0000000140525150
};
void sub_00000001405AD340(Global_140750C80* pPools, SharedRef_1405B0CC0 tShared);   // 0x00000001405AD340
// iblis: differs the reference is taken by value here (a copy the callee releases), which passes the same pointer to a caller temporary

// Clears the entity's component: hands its shared object to the pools (0x1405AD340), then
// releases the object and the shared_ptr it holds.
// 0x00000001405B0CC0
void sub_00000001405B0CC0(Registry_1405B0CC0* pRegistry, unsigned int nEntity)
{
    Pool_1405B0CC0& tPool = pRegistry->Assure();
    Component_1405B0CC0* pComponent = &tPool.pComponents[tPool.pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    if (pComponent->tShared.pShared)
    {
        Global_140750C80* pPools = sub_0000000140750C80();
        sub_00000001405AD340(pPools, pComponent->tShared);
    }
    pComponent->tShared.Release();
    if (Resource_1405D3C30* pResource = pComponent->pResource)
        pResource->Release();
    pComponent->pResource = 0;
    _ReadWriteBarrier();
    pComponent->pObject = 0;
    RefCount_1405B0CC0* pRefCount = pComponent->pRefCount;
    pComponent->pRefCount = 0;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
