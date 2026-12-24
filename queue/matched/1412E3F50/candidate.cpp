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
struct Owner_1412E3F50
{
    char aUnk00[0x18];
    char tMember[1];                            // 0x18
};

struct sub_000000014137A430Obj;
void sub_000000014137A430(sub_000000014137A430Obj* p);   // 0x000000014137A430

// 0x00000001412E3F50
Owner_1412E3F50* sub_00000001412E3F50(Owner_1412E3F50* pObject, unsigned int nFlags)
{
    sub_000000014137A430((sub_000000014137A430Obj*)pObject->tMember);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
