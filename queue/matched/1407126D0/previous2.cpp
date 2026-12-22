#include "D2R/Allocator.h"
// Deleting destructor of a generated message with one owned sub-message; the default instance owns none.

struct Owned_140712390
{
    virtual ~Owned_140712390();
};
extern Owned_140712390* g_0000000141DDCD10;   // 0x0000000141DDCD10

struct Owned_00000001407126D0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Message_00000001407126D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char _unk0x10[0x20];
    Owned_00000001407126D0* pChild;         // 0x30
};

void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern const char g_0000000141748A20[];   // 0x0000000141748A20
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001407126D0
Message_00000001407126D0* sub_00000001407126D0(Message_00000001407126D0* pThis, unsigned int nFlags)
{
    if (static_cast<void*>(pThis) == static_cast<void*>(g_0000000141DDCD10))
        pThis->pVtbl = g_0000000141748A20;
    else
    {
        pThis->pVtbl = g_0000000141748A20;
        if (pThis->pChild)
            pThis->pChild->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
