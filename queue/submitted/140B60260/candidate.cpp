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

void sub_0000000140B60170(void* pObject);   // 0x0000000140B60170
extern const char g_000000014177DDB0[];   // 0x000000014177DDB0

struct Object_140B60260
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x48];
    IAllocator* pAllocator;                 // 0x50
    void* pBuffer;                          // 0x58
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, gives the buffer at +0x58 back to
// the object's own allocator, runs the base destructor, then frees the object when asked to.
// 0x0000000140B60260
Object_140B60260* sub_0000000140B60260(Object_140B60260* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014177DDB0;
    pObject->pAllocator->Free(pObject->pBuffer);
    sub_0000000140B60170(pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
