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

struct Array_140E5F3C0;
void sub_0000000140E5F3C0(Array_140E5F3C0* pArray);   // 0x0000000140E5F3C0
extern const char g_00000001416CBEB8[];   // 0x00000001416CBEB8

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140F424C0
void* sub_0000000140F424C0(void* pObject, unsigned int nFlags)
{
    sub_0000000140E5F3C0((Array_140E5F3C0*)(reinterpret_cast<char*>(pObject) + 0x68));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416CBEB8;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
