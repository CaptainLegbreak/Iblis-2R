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

extern const char g_00000001417F01D8[];   // 0x00000001417F01D8
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0
void sub_0000000140AA96B0(void* p0);   // 0x0000000140AA96B0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000141298550
void* sub_0000000141298550(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417F01D8;
    sub_0000000140724520((Array_140724520*)(reinterpret_cast<char*>(pObject) + 0x40));
    sub_0000000140A7CCF0(reinterpret_cast<char*>(pObject) + 0x30);
    sub_0000000140AA96B0(reinterpret_cast<char*>(pObject) + 0x8);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014176C5F0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
