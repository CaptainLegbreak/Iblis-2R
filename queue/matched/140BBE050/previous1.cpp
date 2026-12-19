struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141788BF8[];   // 0x0000000141788BF8
extern const char g_0000000141788BB8[];   // 0x0000000141788BB8
extern const char g_0000000141788C68[];   // 0x0000000141788C68

struct Object_140BBE050
{
    const void* pVtbl00;    // 0x00
    const void* pVtbl08;    // 0x08
    const void* pVtbl10;    // 0x10
};

// Scalar deleting destructor of a class with three interface bases: resets the vtables, then frees through the default allocator.
// 0x0000000140BBE050
Object_140BBE050* sub_0000000140BBE050(Object_140BBE050* pObject, unsigned int nFlags)
{
    pObject->pVtbl00 = g_0000000141788BF8;
    pObject->pVtbl08 = g_0000000141788BB8;
    pObject->pVtbl10 = g_0000000141788C68;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
