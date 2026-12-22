extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <intrin.h>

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
static DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
static Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// An intrusive reference whose last release calls its slot 1.
struct Counted_140FD6DC0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

extern const char g_00000001417B9EF0[];   // 0x00000001417B9EF0

struct Object_140FD6DC0
{
    const void* pVtbl;                      // 0x00
    char a08[0x18];
    Counted_140FD6DC0* pCounted;            // 0x20
    char a28[0x08];
    Shared_0000000140614050* pShared;       // 0x30
};

// Scalar deleting destructor: drops the shared and the counted references, then frees (bit 0).
// 0x0000000140FD6DC0
Object_140FD6DC0* sub_0000000140FD6DC0(Object_140FD6DC0* pThis, unsigned int nFlags)
{
    *(const void* volatile*)&pThis->pVtbl = g_00000001417B9EF0;
    _ReadWriteBarrier();
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    Counted_140FD6DC0* pCounted = pThis->pCounted;
    if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefs, -1) == 1)
        pCounted->Release();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
