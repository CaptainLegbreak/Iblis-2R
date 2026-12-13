// Destructor (the compiler's ??__F symbol) of a global critical section with a reference-counted pointer: drops the
// pointer's reference, destroying and freeing it when it was the last, then deletes the critical section.
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* pCriticalSection);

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

struct LockedSharedPointer
{
    char aCriticalSection[0x28];   // +0x00
    SharedObject* pShared;         // +0x28
    bool bFlag;                    // +0x30
};
extern LockedSharedPointer g_0000000141E29320;   // 0x0000000141E29320

// 0x00000001415B9500
void sub_00000001415B9500()
{
    SharedObject* pShared = g_0000000141E29320.pShared;
    if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_00000001407C14D0()->tAllocator.Free(pShared);
    }

    DeleteCriticalSection(g_0000000141E29320.aCriticalSection);
}
