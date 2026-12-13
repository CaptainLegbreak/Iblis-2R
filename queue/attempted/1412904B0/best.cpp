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
extern void* g_00000001417EEFC0[];   // 0x00000001417EEFC0

struct Object_1412904B0
{
    void** pVtbl;           // 0x00
    void* pFirst;           // 0x08
    void* pSecond;          // 0x10
    char _unk0x18[8];       // 0x18
    int nCount;             // 0x20
};

// Allocates (0x28 bytes, 16-aligned) and constructs the object: vtable, then its fields zeroed.
// 0x00000001412904B0
Object_1412904B0* sub_00000001412904B0()
{
    Object_1412904B0* pObject = (Object_1412904B0*)GetAllocator()->Alloc(0x28, 0x10);
    if (pObject)
    {
        pObject->pVtbl = g_00000001417EEFC0;
        pObject->pFirst = nullptr;
        pObject->pSecond = nullptr;
        pObject->nCount = 0;
        return pObject;
    }
    return nullptr;
}
