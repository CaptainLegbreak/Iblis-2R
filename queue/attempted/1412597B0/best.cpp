struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
extern void* g_0000000117E7CB8[];   // 0x0000000117E7CB8

struct Object_11412597B0
{
    void** pVtbl;           // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    void* pThird;           // 0x18
};

// Allocates (0x20 bytes, 16-aligned) and constructs the object: vtable, then its fields zeroed.
// 0x00000001412597B0
Object_11412597B0* sub_00000001412597B0()
{
    Object_11412597B0* pObject = (Object_11412597B0*)GetAllocator()->Alloc(0x20, 0x10);
    if (pObject)
    {
        pObject->pVtbl = g_0000000117E7CB8;
        pObject->pFirst = nullptr;
        pObject->pSecond = nullptr;
        pObject->pThird = nullptr;
        return pObject;
    }
    return nullptr;
}
