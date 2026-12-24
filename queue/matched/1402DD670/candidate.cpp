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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416459C8[];   // 0x00000001416459C8
extern const char g_0000000141645A60[];   // 0x0000000141645A60

// The complete object: a virtual-base table pointer first, the subobject this function is entered with at +0x10.
struct Object_1402DD670
{
    const int* pVbtable;                    // 0x00
    char _unk0x08[0x08];
    const void* pSubVtbl;                   // 0x10
};

// Deleting destructor entered through the subobject at +0x10: resets the virtual base's vtable and the subobject's,
// then frees the complete object through the default allocator if asked.
// 0x00000001402DD670
Object_1402DD670* sub_00000001402DD670(const void** pSubobject, unsigned int nFlags)
{
    struct { Object_1402DD670* v; } pThisHeld;   // non-original: a one-member struct decides the register
    pThisHeld.v = reinterpret_cast<Object_1402DD670*>((unsigned long long)pSubobject - 0x10);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pSubobject) - 0x10 + reinterpret_cast<const int* const*>(pSubobject)[-2][1]) = g_00000001416459C8;
    *pSubobject = g_0000000141645A60;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThisHeld.v)
            pAllocator->Free(pThisHeld.v);
    }
    return pThisHeld.v;
}
