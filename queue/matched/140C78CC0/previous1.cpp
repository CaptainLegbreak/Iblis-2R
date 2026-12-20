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

void sub_0000000140C06D10(void* p0);   // 0x0000000140C06D10
extern const char g_000000014178BF00[];   // 0x000000014178BF00
extern const char g_000000014178BE90[];   // 0x000000014178BE90

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140C78CC0
void* sub_0000000140C78CC0(void* pObject, unsigned int nFlags)
{
    sub_0000000140C06D10(reinterpret_cast<char*>(pObject) + 0x18);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x8) = g_000000014178BF00;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014178BE90;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
