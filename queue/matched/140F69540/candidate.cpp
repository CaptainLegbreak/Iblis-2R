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
extern const char g_000000014169B820[];   // 0x000000014169B820
static DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
static Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// An intrusive reference whose last release calls its slot 1.
struct Counted_140F69540
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

extern const char g_00000001416CCC48[];   // 0x00000001416CCC48

struct Object_140F69540
{
    const void* pVtbl;                      // 0x00
    char a08[0x18];
    Counted_140F69540* pCounted;            // 0x20
    char a28[0x08];
    Shared_00000001405A5060* pShared;       // 0x30
};

// Scalar deleting destructor: drops the shared and the counted references, then frees (bit 0).
// 0x0000000140F69540
Object_140F69540* sub_0000000140F69540(Object_140F69540* pThis, unsigned int nFlags)
{
    *(const void* volatile*)&pThis->pVtbl = g_00000001416CCC48;
    _ReadWriteBarrier();
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    Counted_140F69540* pCounted = pThis->pCounted;
    if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefs, -1) == 1)
        pCounted->Release();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
