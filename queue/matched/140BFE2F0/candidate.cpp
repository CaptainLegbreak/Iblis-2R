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

struct Object_140B8C150;
void sub_0000000140B8C150(Object_140B8C150* pThis);   // 0x0000000140B8C150
extern const char g_00000001416697B8[];   // 0x00000001416697B8

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140BFE2F0
void* sub_0000000140BFE2F0(void* pObject, unsigned int nFlags)
{
    sub_0000000140B8C150((Object_140B8C150*)(reinterpret_cast<char*>(pObject) + 0x20));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416697B8;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
