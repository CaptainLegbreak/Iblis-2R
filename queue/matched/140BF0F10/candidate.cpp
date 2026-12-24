// Scalar deleting destructor: destroys the member at +0x10, then frees through the default allocator when bit 0 is set.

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
struct Owner_140BF0F10
{
    char aUnk00[0x10];
    char tMember[1];                            // 0x10
};

struct sub_0000000140BEA750_Obj;
void sub_0000000140BEA750(sub_0000000140BEA750_Obj* pThis);   // 0x0000000140BEA750

// 0x0000000140BF0F10
Owner_140BF0F10* sub_0000000140BF0F10(Owner_140BF0F10* pObject, unsigned int nFlags)
{
    sub_0000000140BEA750((sub_0000000140BEA750_Obj*)pObject->tMember);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
