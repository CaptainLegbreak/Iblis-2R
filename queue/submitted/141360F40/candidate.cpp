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
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites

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

struct Object_141360F40
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    char tMember[0x20];                     // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x10, restores the base
// vtable, and frees the object through the default allocator when asked to.
// 0x0000000141360F40
Object_141360F40* sub_0000000141360F40(Object_141360F40* pObject, unsigned int nFlags)
{
    sub_0000000140085E30(pObject->tMember);
    pObject->pVtbl = g_000000014175CFD0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
