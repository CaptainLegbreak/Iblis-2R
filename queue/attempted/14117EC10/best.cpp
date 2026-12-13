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
extern const char g_00000001417CAD18[];   // 0x00000001417CAD18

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

struct Object_14117EC10
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
};

// Allocates a 0x20-byte object from the default allocator and sets it up empty (n1C = 1).
// 0x000000014117EC10
Object_14117EC10* sub_000000014117EC10()
{
    Object_14117EC10* pObject = (Object_14117EC10*)GetAllocator()->Alloc(0x20, 0x10);
    if (!pObject)
        return nullptr;
    pObject->p08 = nullptr;
    pObject->pVtbl = g_00000001417CAD18;
    pObject->p10 = nullptr;
    pObject->n18 = 0;
    pObject->n1C = 1;
    return pObject;
}
