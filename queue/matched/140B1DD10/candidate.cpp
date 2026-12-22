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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern _RTL_SRWLOCK_STUB g_0000000141E53758;   // 0x0000000141E53758

// An intrusive list link: the previous link, and the next object (bit 0 set: the list's end, untagged).
struct Link_140B1DD10
{
    Link_140B1DD10* pPrev;   // 0x00
    char* pNext;             // 0x08

    Link_140B1DD10* NextLink()
    {
        char* pObject = pNext;
        if (((unsigned long long)pObject & 1) || !pObject)
            return (Link_140B1DD10*)((unsigned long long)pObject & ~1ull);
        int nOffset = (int)(long long)this - (int)(long long)pPrev->pNext;
        return (Link_140B1DD10*)(pObject + nOffset);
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

struct Shared_140B1DD10
{
    Link_140B1DD10 tLink;      // 0x00
    char pad10[0x08];
    volatile long nRefs;       // 0x18
};

void sub_0000000140B1C160(Shared_140B1DD10* pObject);   // 0x0000000140B1C160

// Drops a reference; the last one takes the object off its list under the lock, destroys it and frees it.
// 0x0000000140B1DD10
void sub_0000000140B1DD10(Shared_140B1DD10* pObject)
{
    if (!pObject)
        return;
    if (_InterlockedExchangeAdd(&pObject->nRefs, -1) != 0)
        return;
    AcquireSRWLockExclusive(&g_0000000141E53758);
    pObject->tLink.Unlink();
    ReleaseSRWLockExclusive(&g_0000000141E53758);
    sub_0000000140B1C160(pObject);
    GetAllocator()->Free(pObject);
}
