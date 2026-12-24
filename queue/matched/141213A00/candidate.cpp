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

extern const char g_0000000141702BA8[];   // 0x0000000141702BA8
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0
void sub_0000000140A2F860(void* p0);   // 0x0000000140A2F860
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000141213A00
void* sub_0000000141213A00(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141702BA8;
    sub_00000001406B4820((Array_1406B4820*)(reinterpret_cast<char*>(pObject) + 0x40));
    sub_0000000140A02FE0(reinterpret_cast<char*>(pObject) + 0x30);
    sub_0000000140A2F860(reinterpret_cast<char*>(pObject) + 0x8);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014167F0C8;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
