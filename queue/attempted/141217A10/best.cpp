extern const char g_00000001417DF798[];   // 0x00000001417DF798

// Allocates a 0x20-byte object (16-byte aligned) from the default allocator and constructs it empty.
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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Object_141217A10
{
    Object_141217A10()
    {
        pVtbl = g_00000001417DF798;
        p08 = 0;
        p10 = 0;
        p18 = 0;
    }

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// 0x0000000141217A10
Object_141217A10* sub_0000000141217A10()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    void* pMemory = pAllocator->Allocate(0x20, 0x10);
    Object_141217A10* pObject = 0;
    if (pMemory)
    {
        pObject = new (pMemory) Object_141217A10();
    }
    return pObject;
}
