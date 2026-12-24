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

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_140F41450;
void sub_0000000140F41450(Object_140F41450* pThis);   // 0x0000000140F41450
struct Object_141040960;
void sub_0000000141040960(Object_141040960* pThis);   // 0x0000000141040960

extern const char g_00000001416C91C8[];   // 0x00000001416C91C8
extern const char g_00000001416CEC78[];   // 0x00000001416CEC78

struct Object_140F13B70
{
    const void* pVtbl;                      // 0x00
    char a08[0x18];
    Shared_00000001405A5060* pShared;       // 0x20
    const void* pMemberVtbl;                // 0x28
    char a30[0x78];
    char tMemberA8[0x18];                   // 0xA8
};

// Scalar deleting destructor: destroys the members, drops the shared reference, then frees (bit 0).
// 0x0000000140F13B70
Object_140F13B70* sub_0000000140F13B70(Object_140F13B70* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416C91C8;
    sub_0000000140F41450((Object_140F41450*)pThis->tMemberA8);
    pThis->pMemberVtbl = g_00000001416CEC78;
    sub_0000000141040960((Object_141040960*)&pThis->pMemberVtbl);
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
