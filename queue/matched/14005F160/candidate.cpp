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

struct Object_14005F160
{
    void* pUnknown00;
};

// Scalar deleting destructor of a class with a trivial destructor (compiler-made in the original).
// 0x000000014005F160
Object_14005F160* sub_000000014005F160(Object_14005F160* pObject, unsigned int nFlags)
{
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject != nullptr)
        {
            pAllocator->Free(pObject);
        }
    }
    return pObject;
}
