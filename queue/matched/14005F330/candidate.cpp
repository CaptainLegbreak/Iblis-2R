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

struct Object_14005F330
{
    void* pUnknown00;
};

// Scalar deleting destructor of a class with a trivial destructor (compiler-made in the original).
// 0x000000014005F330
Object_14005F330* sub_000000014005F330(Object_14005F330* pObject, unsigned int nFlags)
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
