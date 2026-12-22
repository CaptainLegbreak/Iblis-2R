struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141732030[];   // 0x0000000141732030
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// The complete object: a virtual-base table pointer first, the subobject this function is entered with at +0x10.
struct Object_140326B60
{
    const int* pVbtable;                    // 0x00
    char _unk0x08[0x08];
    const void* pSubVtbl;                   // 0x10
};

// Deleting destructor entered through the subobject at +0x10: resets the virtual base's vtable and the subobject's,
// then frees the complete object through the default allocator if asked.
// 0x0000000140326B60
Object_140326B60* sub_0000000140326B60(const void** pSubobject, unsigned int nFlags)
{
    struct { Object_140326B60* v; } pThisHeld;   // non-original: a one-member struct decides the register
    pThisHeld.v = reinterpret_cast<Object_140326B60*>((unsigned long long)pSubobject - 0x10);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pSubobject) - 0x10 + reinterpret_cast<const int* const*>(pSubobject)[-2][1]) = g_0000000141732030;
    *pSubobject = g_00000001417320E0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThisHeld.v)
            pAllocator->Free(pThisHeld.v);
    }
    return pThisHeld.v;
}
