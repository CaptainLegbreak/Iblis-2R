struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Tree;
void sub_00000001400E8000(Tree* p0);   // 0x00000001400E8000
void sub_00000001414514C0(void* p0, void* p1);   // 0x00000001414514C0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x000000014145EBE0
void* sub_000000014145EBE0(void* pObject, unsigned int nFlags)
{
    sub_00000001400E8000(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0x1B0));
    sub_00000001400E8000(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0x160));
    sub_00000001400E8000(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0x110));
    sub_00000001400E8000(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0xC0));
    void** ppMember18 = reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x18);
    sub_00000001414514C0(ppMember18, *ppMember18);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
