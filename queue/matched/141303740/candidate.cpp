// Scalar deleting destructor of a class whose own destructor only restores its base's vtable (0x141715720); frees
// through the default allocator when bit 0 is set.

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
extern const char g_0000000141715720[];   // 0x0000000141715720

struct Object_141303740
{
    const void* pVtbl;                          // 0x00
};

// 0x0000000141303740
Object_141303740* sub_0000000141303740(Object_141303740* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141715720;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
