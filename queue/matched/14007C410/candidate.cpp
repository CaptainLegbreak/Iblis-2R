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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
extern const char g_000000014162CCD8[];   // 0x000000014162CCD8

struct Object_14007C410
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, destroys the member at +0x18,
// then frees the object when asked to.
// 0x000000014007C410
Object_14007C410* sub_000000014007C410(Object_14007C410* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014162CCD8;
    sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
