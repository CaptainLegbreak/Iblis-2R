// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Object
{
    const void* pVtbl;
};
extern const char g_00000001417388B0[];   // 0x00000001417388B0

// Scalar deleting destructor (compiler-made in the original): sets the vtable, then frees when bit 0 is set.
// 0x0000000141331EC0
Object* sub_0000000141331EC0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417388B0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
