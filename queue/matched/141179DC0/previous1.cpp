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

extern const char g_00000001417CC018[];   // 0x00000001417CC018

struct Object_141179DC0
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    unsigned char a18[8];

    Object_141179DC0() : p08(nullptr)
    {
        pVtbl = g_00000001417CC018;
        p10 = nullptr;
        for (int i = 0; i < 8; ++i)
            a18[i] = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// 0x0000000141179DC0
Object_141179DC0* sub_0000000141179DC0()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    return pMemory ? new (pMemory) Object_141179DC0() : nullptr;
}
