// Scalar deleting destructor: destroys the member at +0x18, then frees through the default allocator when bit 0 is set.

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
struct Owner_14008B4D0
{
    char aUnk00[0x18];
    char tMember[1];                            // 0x18
};

struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

// 0x000000014008B4D0
Owner_14008B4D0* sub_000000014008B4D0(Owner_14008B4D0* pObject, unsigned int nFlags)
{
    sub_000000014008DC40((TaggedSlot14008DC40*)pObject->tMember);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
