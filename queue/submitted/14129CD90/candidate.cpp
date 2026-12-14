inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

extern void* g_00000001417F0010[];   // 0x00000001417F0010

struct Object_14129CD90
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40 (left as allocated)
    void* p48;                              // 0x48
    void* p50;                              // 0x50

    Object_14129CD90()
    {
        pVtbl = g_00000001417F0010;
        p08 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        p30 = nullptr;
        p38 = nullptr;
        p10 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
    }
};

// Allocates and constructs the object on the default allocator.
// 0x000000014129CD90
Object_14129CD90* sub_000000014129CD90()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Object_14129CD90), 0x10);
    return new (pMemory) Object_14129CD90;
}
