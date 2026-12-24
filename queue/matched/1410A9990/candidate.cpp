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
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct Instance_14154A810;
extern Instance_14154A810* g_0000000141DCCFF8;   // 0x0000000141DCCFF8
struct Holder_140BBB820;
void sub_0000000140BBB820(Holder_140BBB820* pThis);   // 0x0000000140BBB820

// Installs the new object and destroys and frees the one it replaces.
// 0x00000001410A9990
void sub_00000001410A9990(void* pUnused, Instance_14154A810* pNew)
{
    Instance_14154A810* pOld = g_0000000141DCCFF8;
    g_0000000141DCCFF8 = pNew;
    if (pOld)
    {
        sub_0000000140BBB820((Holder_140BBB820*)pOld);
        GetAllocator()->Free(pOld);
    }
}
