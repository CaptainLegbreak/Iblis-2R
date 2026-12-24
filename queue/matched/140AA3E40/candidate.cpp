struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern _RTL_SRWLOCK_STUB g_0000000141D643A8;   // 0x0000000141D643A8

// An intrusive list link: the previous link, and the next object (bit 0 set: the list's end, untagged).
struct Link_140AA3E40
{
    Link_140AA3E40* pPrev;   // 0x00
    char* pNext;             // 0x08

    Link_140AA3E40* NextLink()
    {
        char* pObject = pNext;
        if (((unsigned long long)pObject & 1) || !pObject)
            return (Link_140AA3E40*)((unsigned long long)pObject & ~1ull);
        int nOffset = (int)(long long)this - (int)(long long)pPrev->pNext;
        return (Link_140AA3E40*)(pObject + nOffset);
    }

    void Unlink()
    {
        if (pPrev)
        {
            NextLink()->pPrev = pPrev;
            pPrev->pNext = pNext;
            pPrev = nullptr;
            pNext = nullptr;
        }
    }
};

struct Shared_140AA3E40
{
    Link_140AA3E40 tLink;      // 0x00
    char pad10[0x08];
    volatile long nRefs;       // 0x18
};

void sub_0000000140AA2290(Shared_140AA3E40* pObject);   // 0x0000000140AA2290

// Drops a reference; the last one takes the object off its list under the lock, destroys it and frees it.
// 0x0000000140AA3E40
void sub_0000000140AA3E40(Shared_140AA3E40* pObject)
{
    if (!pObject)
        return;
    if (_InterlockedExchangeAdd(&pObject->nRefs, -1) != 0)
        return;
    AcquireSRWLockExclusive(&g_0000000141D643A8);
    pObject->tLink.Unlink();
    ReleaseSRWLockExclusive(&g_0000000141D643A8);
    sub_0000000140AA2290(pObject);
    GetAllocator()->Free(pObject);
}
