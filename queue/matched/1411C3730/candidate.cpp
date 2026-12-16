extern const char g_00000001417CE2F8[];   // 0x00000001417D2968

// Allocates a message object from the default allocator and constructs it empty.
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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Object_1411A7BC0
{
    Object_1411A7BC0() : pVtbl(g_00000001417CE2F8), p08(0)
    {
        p18 = 0;
        p20 = 0;
        n28 = 0;
        p30 = 0;
        p38 = 0;
        n40 = 0;
        p10 = 0;
    }

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// 0x00000001411C3730
Object_1411A7BC0* sub_00000001411C3730()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(0x48, 0x10)) Object_1411A7BC0();
}
