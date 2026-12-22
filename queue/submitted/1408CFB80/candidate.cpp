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

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

// The pointer as it is passed on: the callee drops the reference.
struct RawRef_1406DAE40
{
    SharedObject* pObject;
};
// Intrusive pointer with a 16-bit count.
struct SharedRef_1408CFB80
{
    SharedObject* pShared;
    SharedRef_1408CFB80(const SharedRef_1408CFB80& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd16(&pShared->nRefs, 1);
    }
    ~SharedRef_1408CFB80()
    {
        Drop();
    }
    void Drop()
    {
        SharedObject* p = pShared;
        if (p && _InterlockedExchangeAdd16(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            sub_00000001407C14D0()->tAllocator.Free(p);
        }
    }
    void Reset()
    {
        Drop();
        pShared = 0;
    }
};
void sub_000000014061CB20(Pools* pPools, RawRef_1406DAE40& tObject);   // 0x000000014061CB20
struct Shared_00000001415BB330;
extern Shared_00000001415BB330* g_0000000141E4BF48;   // 0x0000000141E4BF48

// 0x00000001408CFB80
void sub_00000001408CFB80()
{
    if (reinterpret_cast<SharedRef_1408CFB80&>(g_0000000141E4BF48).pShared)
    {
        Pools* pPools = sub_00000001407C14D0();
        RawRef_1406DAE40 tObject = { reinterpret_cast<SharedRef_1408CFB80&>(g_0000000141E4BF48).pShared };
        if (tObject.pObject)
            _InterlockedExchangeAdd16(&tObject.pObject->nRefs, 1);
        sub_000000014061CB20(pPools, tObject);
        reinterpret_cast<SharedRef_1408CFB80&>(g_0000000141E4BF48).Reset();
    }
}
