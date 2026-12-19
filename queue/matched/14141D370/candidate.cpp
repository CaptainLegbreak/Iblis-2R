// Scalar deleting destructor: drops the owned object held when the kind is 3, clears the kind, destroys the member at 0x08, restores the base vtable and frees itself on bit 0.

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

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_0000000141810100[];   // 0x0000000141810100
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Owned_14141D370
{
    virtual void Destroy(int bFree) = 0;
};

struct Object_14141D370
{
    const void* pVtbl;          // 0x00
    char unk0x08[0x18];         // 0x08
    Owned_14141D370* pOwned;    // 0x20
    int nKind;                  // 0x28
};

// 0x000000014141D370
Object_14141D370* sub_000000014141D370(Object_14141D370* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141810100;
    if (pThis->nKind)
    {
        if (pThis->nKind == 3 && pThis->pOwned)
            pThis->pOwned->Destroy(1);
        pThis->nKind = 0;
    }
    sub_0000000140A7CCF0(pThis->unk0x08);
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
