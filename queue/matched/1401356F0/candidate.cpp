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

void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs this caller passes only the object; the other declarations list registers the destructor never reads
struct Instance_1415221C0;
extern Instance_1415221C0* g_0000000141D23628;   // 0x0000000141D23628

// Installs the new object and destroys and frees the one it replaces.
// 0x00000001401356F0
void sub_00000001401356F0(void* pUnused, Instance_1415221C0* pNew)
{
    Instance_1415221C0* pOld = g_0000000141D23628;
    g_0000000141D23628 = pNew;
    if (pOld)
    {
        sub_00000001405F4490((char*)pOld);
        GetAllocator()->Free(pOld);
    }
}
