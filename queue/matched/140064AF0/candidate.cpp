// 0x0000000140064AF0: releases an object's two blocks.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Control_140B431C0;

void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0

extern void* g_0000000141C1BED0;   // 0x0000000141C1BED0
extern _RTL_SRWLOCK g_0000000141C1BED8;   // 0x0000000141C1BED8

struct Object_140064AF0
{
    char aUnk00[0x08];
    void* pHeap;                                     // +0x08
    void* pPooled;                                   // +0x10
};

// Returns the pooled block to the registry at 0x141C1BED0 under its lock, then frees the heap block.
// 0x0000000140064AF0
void sub_0000000140064AF0(Object_140064AF0* pObject)
{
    void* pPooled = pObject->pPooled;
    AcquireSRWLockExclusive(&g_0000000141C1BED8);
    sub_0000000140B437E0((Control_140B431C0*)g_0000000141C1BED0, pPooled);
    ReleaseSRWLockExclusive(&g_0000000141C1BED8);
    void* pHeap = pObject->pHeap;
    IAllocator* pAllocator = GetAllocator();
    if (pHeap)
        pAllocator->Free(pHeap);
}
