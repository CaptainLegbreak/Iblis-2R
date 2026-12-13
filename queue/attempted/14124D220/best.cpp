extern const char g_00000001417E5900[];   // 0x00000001417E5900

// Allocates a small object from the default allocator and constructs it empty.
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
struct Object_14124D220
{
    Object_14124D220() : p08(0)
    {
        pVtbl = g_00000001417E5900;
        n10 = 0;
        n20 = 0;
    }

    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10
    void* p18;                              // 0x18
    unsigned n20;                           // 0x20
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

// 0x000000014124D220
Object_14124D220* sub_000000014124D220()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return new (pAllocator->Alloc(0x28, 0x10)) Object_14124D220();
}
