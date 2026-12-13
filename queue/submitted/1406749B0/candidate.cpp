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
extern const char g_000000014173F1D8[];   // 0x000000014173F1D8
void EnumType_000000014014D5A0(void* pObject);   // 0x00000001406657F0

// Scalar deleting destructor (compiler-made in the original): sets the vtable, destroys the members or base, then
// frees when bit 0 of the flags is set.
// 0x00000001406749B0
Object* sub_00000001406749B0(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014173F1D8;
    EnumType_000000014014D5A0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
