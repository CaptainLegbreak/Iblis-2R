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
struct Object
{
    const void* pVtbl;
};
extern const char g_00000001417BFE98[];   // 0x00000001417BFE98
void sub_0000000141125CF0(void* pObject);   // 0x0000000141125CF0

// Scalar deleting destructor (compiler-made in the original): sets the vtable, destroys the members or base, then
// frees when bit 0 of the flags is set.
// 0x0000000141127650
Object* sub_0000000141127650(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BFE98;
    sub_0000000141125CF0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
