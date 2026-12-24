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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014162CCD8[];   // 0x000000014162CCD8
struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Owned_140BACB60
{
    const void* pVtbl;       // 0x00
    char pad8[0x10];
    char tMember[8];         // 0x18
};

struct Holder_140BACB60
{
    char pad0[0x10];
    Owned_140BACB60* pOwned; // 0x10
};

// 0x0000000140BACB60
void sub_0000000140BACB60(Holder_140BACB60* pHolder)
{
    Owned_140BACB60* pOwned = pHolder->pOwned;
    if (pOwned)
    {
        pOwned->pVtbl = g_000000014162CCD8;
        sub_000000014007E4D0((TaggedSlot14007E4D0*)pOwned->tMember);
        GetAllocator()->Free(pOwned);
    }
}
