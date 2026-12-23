// Destroys and frees the object at +0x10: its destructor (vtable, then the member at +0x18) inlined, then operator
// delete through the default allocator.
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141718CA8[];   // 0x0000000141718CA8
struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Owned_140C27A50
{
    const void* pVtbl;       // 0x00
    char pad8[0x10];
    char tMember[8];         // 0x18
};

struct Holder_140C27A50
{
    char pad0[0x10];
    Owned_140C27A50* pOwned; // 0x10
};

// 0x0000000140C27A50
void sub_0000000140C27A50(Holder_140C27A50* pHolder)
{
    Owned_140C27A50* pOwned = pHolder->pOwned;
    if (pOwned)
    {
        pOwned->pVtbl = g_0000000141718CA8;
        sub_000000014008DC40((TaggedSlot14008DC40*)pOwned->tMember);
        GetAllocator()->Free(pOwned);
    }
}
