// 0x00000001411D5FF0  lane 2r-djd1
// Allocates and constructs a 0x20-byte object from the default allocator (installed on first use); null when the
// allocation fails.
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

extern const char g_00000001417D52D8[];   // 0x00000001417D52D8

struct Object_1411D5FF0
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18

    Object_1411D5FF0()
    {
        pVtbl = g_00000001417D52D8;
        p08 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
// 0x00000001411D5FF0
Object_1411D5FF0* sub_00000001411D5FF0()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    Object_1411D5FF0* pResult = nullptr;
    if (pMemory)
        pResult = new (pMemory) Object_1411D5FF0();
    return pResult;
}
