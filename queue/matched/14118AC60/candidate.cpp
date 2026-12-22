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

extern const char g_00000001417CB4D0[];   // 0x00000001417CB4D0

struct Object_14118AC60
{
    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    void* p10;                      // 0x10
    unsigned char a18[4];

    Object_14118AC60() : p08(nullptr)
    {
        pVtbl = g_00000001417CB4D0;
        p10 = nullptr;
        a18[0] = 0;
        a18[1] = 0;
        a18[2] = 0;
        a18[3] = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// 0x000000014118AC60
Object_14118AC60* sub_000000014118AC60()
{
    void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
    return pMemory ? new (pMemory) Object_14118AC60() : nullptr;
}
