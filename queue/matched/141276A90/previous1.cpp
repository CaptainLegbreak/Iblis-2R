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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417EB9D8[];   // 0x00000001417EB9D8
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pArray);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// The inlined operator delete[]: frees through the default allocator unless null.
inline void FreeArray_141276A90(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

// Scalar deleting destructor (compiler-made in the original): runs the destructor body (three repeated fields, an
// owned array, the unknown fields), then frees the object when asked to.
// 0x0000000141276A90
void* sub_0000000141276A90(void* pObject, unsigned int nFlags)
{
    char* p = reinterpret_cast<char*>(pObject);
    *reinterpret_cast<const void**>(p) = g_00000001417EB9D8;
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(p + 0x60));
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(p + 0x48));
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(p + 0x30));
    FreeArray_141276A90(*reinterpret_cast<void**>(p + 0x18));
    sub_0000000140A7CCF0(p + 0x8);
    *reinterpret_cast<const void**>(p) = g_000000014176C5F0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
