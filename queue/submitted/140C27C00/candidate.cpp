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

struct TaggedSlot14008DC40
{
    unsigned long long nValue;
};

struct Object_0000000140C27C00
{
    const void* pVtbl;                  // 0x00
    char unk0x08[0x10];                 // 0x08
    TaggedSlot14008DC40 tSlot;          // 0x18
    char unk0x20[0x30];
    bool bSet;                          // 0x50
};

struct Holder_0000000140C27C00
{
    char unk0x00[0x10];
    Object_0000000140C27C00* pObject;      // 0x10
};

extern const char g_000000014178DAD8[];   // 0x000000014178DAD8
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40

// Deletes the held object: base vtable, clears its flag at +0x50, destroys the tagged slot at +0x18 and frees it.
// 0x0000000140C27C00
void sub_0000000140C27C00(Holder_0000000140C27C00* pHolder)
{
    Object_0000000140C27C00* pObject = pHolder->pObject;
    if (pObject)
    {
        pObject->pVtbl = g_000000014178DAD8;
        pObject->bSet = false;
        sub_000000014008DC40(&pObject->tSlot);
        GetAllocator()->Free(pObject);
    }
}
