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

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_140FC5720;
void sub_0000000140FC5720(Object_140FC5720* pThis);   // 0x0000000140FC5720
struct Object_1410C4C30;
void sub_00000001410C4C30(Object_1410C4C30* pThis);   // 0x00000001410C4C30

extern const char g_00000001417B6728[];   // 0x00000001417B6728
extern const char g_00000001417BC258[];   // 0x00000001417BC258

struct Object_140F97EA0
{
    const void* pVtbl;                      // 0x00
    char a08[0x18];
    Shared_0000000140614050* pShared;       // 0x20
    const void* pMemberVtbl;                // 0x28
    char a30[0x78];
    char tMemberA8[0x18];                   // 0xA8
};

// Scalar deleting destructor: destroys the members, drops the shared reference, then frees (bit 0).
// 0x0000000140F97EA0
Object_140F97EA0* sub_0000000140F97EA0(Object_140F97EA0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417B6728;
    sub_0000000140FC5720((Object_140FC5720*)pThis->tMemberA8);
    pThis->pMemberVtbl = g_00000001417BC258;
    sub_00000001410C4C30((Object_1410C4C30*)&pThis->pMemberVtbl);
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
