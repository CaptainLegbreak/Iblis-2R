// Clean-up of a global reference-counted pointer: when it is set, waits for the object, then drops the reference and
// clears the pointer; the last owner destroys the object and frees it.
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

Pools* sub_0000000140750C80();   // 0x0000000140750C80

// The pointer as it is passed on: the callee drops the reference.
struct RawRef_14066B210
{
    SharedObject* pObject;
};
// Intrusive pointer with a 16-bit count.
struct SharedRef_14085E680
{
    SharedObject* pShared;
    SharedRef_14085E680(const SharedRef_14085E680& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedRef_14085E680()
    {
        Drop();
    }
    void Drop()
    {
        SharedObject* p = pShared;
        if (p && _InterlockedExchangeAdd16(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(p);
        }
    }
    void Reset()
    {
        Drop();
        pShared = 0;
    }
};
void sub_00000001405AD340(Pools* pPools, RawRef_14066B210& tObject);   // 0x00000001405AD340
struct Shared_000000014152CB90;
extern Shared_000000014152CB90* g_0000000141D5CCA0;   // 0x0000000141D5CCA0

// 0x000000014085E680
void sub_000000014085E680()
{
    if (reinterpret_cast<SharedRef_14085E680&>(g_0000000141D5CCA0).pShared)
    {
        Pools* pPools = sub_0000000140750C80();
        RawRef_14066B210 tObject = { reinterpret_cast<SharedRef_14085E680&>(g_0000000141D5CCA0).pShared };
        if (tObject.pObject)
            _InterlockedExchangeAdd16(&tObject.pObject->nRefs, 1);
        sub_00000001405AD340(pPools, tObject);
        reinterpret_cast<SharedRef_14085E680&>(g_0000000141D5CCA0).Reset();
    }
}
