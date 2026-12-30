// iblis: std:c++17
#include <atomic>
#include <intrin.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0c

    __forceinline void ReleaseWeak()
    {
        volatile long* const pn = &nWeaks;
        long nLeft = _InterlockedExchangeAdd(pn, -1);
        if (nLeft - 1 == 0)
            DeleteThis();
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};
struct CRITICAL_SECTION_14006DFD0;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_14006DFD0*);   // 0x000000014154E860
// iblis: differs the import by its Windows name, called with the section
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_14006DFD0*);   // 0x000000014154E858
// iblis: differs the import by its Windows name, called with the section
IAllocator* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator, seen through the interface this unit names

struct Element_141457D50;
void sub_0000000141457D50(Element_141457D50* pFirst, Element_141457D50* pLast);   // 0x0000000141457D50

struct Weak_14145EE00
{
    void* pObject;                          // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline Weak_14145EE00(const Weak_14145EE00& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    __forceinline ~Weak_14145EE00()
    {
        IRefCount* const p = pRep;
        if (p)
            {
            if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                p->DeleteThis();
        }
    }
};
__forceinline bool IncrefNz_14145EE00(IRefCount* p)
{
    long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&p->nUses));
    while (nCount != 0)
    {
        const long nOld = _InterlockedCompareExchange(&p->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}
struct Shared_14145EE00
{
    void* pObject;                          // 0x00
    IRefCount* pRep;                        // 0x08

    __forceinline Shared_14145EE00() : pObject(nullptr), pRep(nullptr) {}
    __forceinline Shared_14145EE00(const Shared_14145EE00& t);
    __forceinline void* get() const { return pObject; }
    __forceinline void From(const Weak_14145EE00& t)
    {
        if (t.pRep)
        {
            pObject = t.pObject;
            pRep = t.pRep;
            if (!IncrefNz_14145EE00(t.pRep))
                pObject = nullptr;
        }
    }
    __forceinline explicit Shared_14145EE00(const Weak_14145EE00& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
        {
            if (!IncrefNz_14145EE00(pRep))
                pObject = nullptr;
        }
    }
    __forceinline ~Shared_14145EE00()
    {
        IRefCount* const p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
                    p->DeleteThis();
            }
        }
    }
};
__forceinline Shared_14145EE00 LockEntry_14145EE00(const Weak_14145EE00& t)
{
    Shared_14145EE00 tResult(t);
    return tResult;
}
struct Entry_14145EE00
{
    Weak_14145EE00 tObject;                 // 0x00
    Weak_14145EE00 tOwner;                  // 0x10
};
struct Pair_14145EE00
{
    Shared_14145EE00 tObject;               // 0x00
    Weak_14145EE00 tOwner;                  // 0x10

    __forceinline Pair_14145EE00(const Entry_14145EE00& t) : tObject(t.tObject), tOwner(t.tOwner) {}
};
struct Entries_14145EE00
{
    Entry_14145EE00* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // the top bit: the elements are not freed

    __forceinline Entry_14145EE00* begin() { return pData; }
    __forceinline Entry_14145EE00* end() { return pData + nSize; }
    __forceinline ~Entries_14145EE00()
    {
        sub_0000000141457D50(reinterpret_cast<Element_141457D50*>(begin()), reinterpret_cast<Element_141457D50*>(end()));
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator* const pAllocator = sub_0000000140B3AC60();
            pAllocator->Free(pAllocation);
        }
    }
};
struct ISender_14145EE00
{
    virtual void Slot0();
    virtual void Send(void* pObject, const Weak_14145EE00& tOwner);
    virtual void Slot2();
    virtual Entries_14145EE00 GetEntries();
    virtual void Flush();
};
struct State_14145EE00
{
    char pad00[0x10];
    std::atomic<bool> bStopped;             // 0x10

    // The flag is an atomic read without ordering, as the library writes it.
    __forceinline bool IsStopped() const
    {
        const char n = __iso_volatile_load8(reinterpret_cast<const volatile char*>(&bStopped));
        return n != 0;
    }
};
struct Sender_14145EE00
{
    char pad00[0x28];
    char aSection[0x28];                    // 0x28
    char pad50[0x70];
    ISender_14145EE00* pSender;             // 0xC0
    char padC8[8];
    State_14145EE00* pState;                // 0xD0

    void sub_000000014145EE00();
};
struct Lock_14145EE00
{
    CRITICAL_SECTION_14006DFD0* p;
    __forceinline explicit Lock_14145EE00(void* pSection)
    {
        EnterCriticalSection(static_cast<CRITICAL_SECTION_14006DFD0*>(pSection));
        p = static_cast<CRITICAL_SECTION_14006DFD0*>(pSection);
    }
    __forceinline ~Lock_14145EE00() { LeaveCriticalSection(p); }
};

// Sends every entry whose object is still alive, then flushes unless it was stopped.
// 0x000000014145EE00
void Sender_14145EE00::sub_000000014145EE00()
{
    Entries_14145EE00 tEntries = pSender->GetEntries();
    for (Entry_14145EE00* it = tEntries.begin(); it != tEntries.end(); ++it)
    {
        const Pair_14145EE00 t(*it);
        Lock_14145EE00 tLock(aSection);
        pSender->Send(t.tObject.pObject, t.tOwner);
    }
    if (!pState->IsStopped())
    {
        Lock_14145EE00 tLock(aSection);
        pSender->Flush();
    }
}
