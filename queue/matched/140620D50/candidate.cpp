extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)
#pragma intrinsic(_InterlockedExchangeAdd)

struct SharedObject_140620D50
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x20];
    short volatile nRefs;          // +0x28
};

struct PoolAllocator_140620D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Global_1407C14D0
{
    char pad000[0x1A8];
    PoolAllocator_140620D50 tAllocator;      // +0x1A8
};

Global_1407C14D0* sub_00000001407C14D0();   // 0x00000001407C14D0

// Intrusive pointer with a 16-bit count; the last owner destroys the object and frees it to the pools.
struct SharedRef_140620D50
{
    SharedObject_140620D50* pShared;

    __forceinline SharedRef_140620D50(const SharedRef_140620D50& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    __forceinline ~SharedRef_140620D50() { Release(); }
    __forceinline void Release()
    {
        SharedObject_140620D50* p = pShared;
        if (p && _InterlockedExchangeAdd16(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(p);
        }
        pShared = 0;
    }
};

// std::shared_ptr control block.
struct RefCount_140620D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;     // 0x08
    long volatile nWeaks;    // 0x0C
};

struct Component_140620D50
{
    char pad00[0x20];
    void* pObject;                      // 0x20
    RefCount_140620D50* pRefCount;      // 0x28
    SharedRef_140620D50 tShared;        // 0x30
};

struct Pool_140620D50
{
    void* pVtbl;                        // 0x00
    unsigned int** pSparse;             // 0x08
    char pad10[0x38 - 0x10];
    Component_140620D50* pComponents;   // 0x38
};

struct Registry_140620D50
{
    Pool_140620D50& Assure();   // 0x00000001405A6DB0
};
void sub_000000014061CB20(Global_1407C14D0* pPools, SharedRef_140620D50 tShared);   // 0x000000014061CB20
// iblis: differs the reference is taken by value here (a copy the callee releases), which passes the same pointer to a caller temporary

// Clears the entity's component: hands its shared object to the pools (0x14061CB20), then
// releases the object and the shared_ptr it holds.
// 0x0000000140620D50
void sub_0000000140620D50(Registry_140620D50* pRegistry, unsigned int nEntity)
{
    Pool_140620D50& tPool = pRegistry->Assure();
    Component_140620D50* pComponent = &tPool.pComponents[tPool.pSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    if (pComponent->tShared.pShared)
    {
        Global_1407C14D0* pPools = sub_00000001407C14D0();
        sub_000000014061CB20(pPools, pComponent->tShared);
    }
    pComponent->tShared.Release();
    pComponent->pObject = 0;
    RefCount_140620D50* pRefCount = pComponent->pRefCount;
    pComponent->pRefCount = 0;
    if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
    {
        pRefCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pRefCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pRefCount->DeleteThis();
    }
}
