// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Object
{
    const void* pVtbl;
    char aMembers[0x40];
};
extern const char g_000000014170BAD0[];   // 0x000000014170BAD0
extern const char g_000000014170BA68[];   // 0x000000014170BA68
struct Table_1407DA990;
void sub_0000000140A02FE0(Table_1407DA990* pThis);   // 0x00000001407DA990

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
// 0x00000001412B3310
Object* sub_00000001412B3310(Object* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014170BAD0;
    sub_0000000140A02FE0((Table_1407DA990*)&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014170BA68;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
