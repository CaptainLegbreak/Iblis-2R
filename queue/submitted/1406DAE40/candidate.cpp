extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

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

inline void ReleaseShared_1406DAE40(SharedObject* pShared)
{
    if (_InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_00000001407C14D0()->tAllocator.Free(pShared);
    }
}

inline void Clear(SharedObject*& pObject)
{
    if (pObject)
        ReleaseShared_1406DAE40(pObject);
    pObject = nullptr;
}

struct SharedRef_1406DAE40
{
    SharedObject* pObject;

    SharedRef_1406DAE40(SharedObject* p) : pObject(p)
    {
        if (pObject)
            _InterlockedExchangeAdd16(&pObject->nRefs, 1);
    }
    SharedRef_1406DAE40(const SharedRef_1406DAE40& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd16(&pObject->nRefs, 1);
    }
    ~SharedRef_1406DAE40()
    {
        if (pObject)
            ReleaseShared_1406DAE40(pObject);
    }
};

// A raw handle: the callee takes over the reference it carries.
struct RawRef_1406DAE40
{
    SharedObject* pObject;
};

void sub_000000014061CB20(Pools* pPools, RawRef_1406DAE40& tObject);   // 0x000000014061CB20

struct Holder_1406DAE40
{
    _RTL_CRITICAL_SECTION tLock;   // 0x00
    SharedObject* pShared;         // 0x28
    bool bActive;                  // 0x30

    void sub_00000001406DAE40(RawRef_1406DAE40 tHandOff);
};

// Takes the held object out under the lock, hands a reference to the pools, then drops the holder's reference and
// clears it.
// 0x00000001406DAE40
void Holder_1406DAE40::sub_00000001406DAE40(RawRef_1406DAE40 tHandOff)
{
    EnterCriticalSection(&tLock);
    SharedRef_1406DAE40 tHeld(pShared);
    LeaveCriticalSection(&tLock);
    if (tHeld.pObject)
    {
        Pools* pPools = sub_00000001407C14D0();
        tHandOff.pObject = tHeld.pObject;
        _InterlockedExchangeAdd16(&tHandOff.pObject->nRefs, 1);
        sub_000000014061CB20(pPools, tHandOff);
        EnterCriticalSection(&tLock);
        Clear(pShared);
        bActive = false;
        LeaveCriticalSection(&tLock);
    }
}
