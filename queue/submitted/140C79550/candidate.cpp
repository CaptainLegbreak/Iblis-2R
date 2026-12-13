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
struct Object_140C79550
{
    const void* pVtbl;       // +0x00
    const void* pVtbl2;      // +0x08, second base
};
extern const char g_0000000141737BC8[];   // 0x0000000141737BC8
extern const char g_000000014178BDC8[];   // 0x000000014178BDC8

// Scalar deleting destructor: resets both base vtables, then frees when bit 0 is set.
// 0x0000000140C79550
Object_140C79550* sub_0000000140C79550(Object_140C79550* pObject, unsigned int nFlags)
{
    pObject->pVtbl2 = g_0000000141737BC8;
    pObject->pVtbl = g_000000014178BDC8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
