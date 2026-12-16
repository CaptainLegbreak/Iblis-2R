// 0x000000014006A120: releases an object's two blocks.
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;

void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0

extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8

struct Object_14006A120
{
    char aUnk00[0x08];
    void* pHeap;                                     // +0x08
    void* pPooled;                                   // +0x10
};

// Returns the pooled block to the registry at 0x141D0B0F0 under its lock, then frees the heap block.
// 0x000000014006A120
void sub_000000014006A120(Object_14006A120* pObject)
{
    void* pPooled = pObject->pPooled;
    AcquireSRWLockExclusive(&g_0000000141D0B0F8);
    sub_0000000140BBDAF0((Registry_14064ACE0*)g_0000000141D0B0F0, pPooled);
    ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
    void* pHeap = pObject->pHeap;
    IAllocator* pAllocator = GetAllocator();
    if (pHeap)
        pAllocator->Free(pHeap);
}
