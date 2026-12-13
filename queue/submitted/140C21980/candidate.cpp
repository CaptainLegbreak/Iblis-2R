struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
extern const char g_000000014178DAD8[];   // 0x000000014178DAD8

struct Object_140C21980
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tSlot[0x38];                       // 0x18
    unsigned char bFlag;                    // 0x50
};

// Scalar deleting destructor (compiler-made in the original): clears the flag at +0x50, resets the vtable,
// releases the slot at +0x18, then frees the object when asked to.
// 0x0000000140C21980
Object_140C21980* sub_0000000140C21980(Object_140C21980* pObject, unsigned int nFlags)
{
    pObject->bFlag = 0;
    pObject->pVtbl = g_000000014178DAD8;
    sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(pObject->tSlot));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
