// Creates an empty object: allocates 0x28 bytes (16-byte aligned) from the allocator, sets its vtable and clears its fields.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_141184D00
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
};
extern const char g_00000001417CB988[];   // 0x00000001417CB988

inline Object_141184D00* Construct(void* pMemory)
{
    Object_141184D00* pObject = static_cast<Object_141184D00*>(pMemory);
    pObject->pVtbl = g_00000001417CB988;
    pObject->p08 = nullptr;
    pObject->n14 = 0;
    pObject->n18 = 0;
    pObject->n1C = 0;
    pObject->p20 = nullptr;
    pObject->n10 = 0;
    return pObject;
}

// 0x0000000141184D00
Object_141184D00* sub_0000000141184D00()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_141184D00), 16);
    return pMemory ? Construct(pMemory) : nullptr;
}
