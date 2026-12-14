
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
struct Owned;
extern const char g_00000001417E9970[];   // 0x00000001417E9970

struct Object_0000000141268920
{
    const void* pVtbl;                  // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    int n28;                            // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    Object_0000000141268920()
    {
        pVtbl = g_00000001417E9970;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        p10 = nullptr;
        p30 = (void*)1;
        p38 = nullptr;
    }
};
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// Allocates a new object from the global allocator (16-byte aligned) and sets its fields to their defaults.
// 0x0000000141268920
Object_0000000141268920* sub_0000000141268920()
{
    void* pMemory = GetAllocator()->Alloc(0x40, 0x10);
    return pMemory ? new (pMemory) Object_0000000141268920() : nullptr;
}
