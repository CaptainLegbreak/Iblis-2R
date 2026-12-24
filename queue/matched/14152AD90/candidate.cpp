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

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct LockedSharedPointer
{
    char aCriticalSection[0x28];   // +0x00
    SharedObject* pShared;         // +0x28
    bool bFlag;                    // +0x30
};
extern LockedSharedPointer g_0000000141D3A0A0;   // 0x0000000141D3A0A0

// 0x000000014152AD90
void sub_000000014152AD90()
{
    SharedObject* pShared = g_0000000141D3A0A0.pShared;
    if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        sub_0000000140750C80()->tAllocator.Free(pShared);
    }

    DeleteCriticalSection(g_0000000141D3A0A0.aCriticalSection);
}
