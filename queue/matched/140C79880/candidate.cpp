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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_140C06C70;
void sub_0000000140C06C70(Object_140C06C70* pThis);   // 0x0000000140C06C70
extern const char g_0000000141737BC8[];   // 0x0000000141737BC8

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C79880
void* sub_0000000140C79880(void* pObject, unsigned int nFlags)
{
    sub_0000000140C06C70((Object_140C06C70*)(reinterpret_cast<char*>(pObject) + 0x20));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141737BC8;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
