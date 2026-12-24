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

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_0000000141723370[];   // 0x0000000141723370
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Owned_14138E550
{
    virtual void Destroy(int bFree) = 0;
};

struct Object_14138E550
{
    const void* pVtbl;          // 0x00
    char unk0x08[0x18];         // 0x08
    Owned_14138E550* pOwned;    // 0x20
    int nKind;                  // 0x28
};

// 0x000000014138E550
Object_14138E550* sub_000000014138E550(Object_14138E550* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141723370;
    if (pThis->nKind)
    {
        if (pThis->nKind == 3 && pThis->pOwned)
            pThis->pOwned->Destroy(1);
        pThis->nKind = 0;
    }
    sub_0000000140A02FE0(pThis->unk0x08);
    pThis->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
