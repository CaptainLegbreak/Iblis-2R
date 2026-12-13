extern const char g_00000001417E0978[];   // 0x00000001417E0978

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
struct Object_14121FA30
{
    Object_14121FA30() : pVtbl(g_00000001417E0978), p08(0)
    {
        p20 = 0;
        p28 = 0;
        n30 = 0;
        p10 = 0;
        p18 = 0;
        p38 = 0;
    }

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
    void* p38;                              // 0x38
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// 0x000000014121FA30
Object_14121FA30* sub_000000014121FA30()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(0x40, 0x10)) Object_14121FA30();
}
