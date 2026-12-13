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

extern const char g_00000001417511C0[];   // 0x00000001417511C0

struct Object_140754700
{
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Alloc(nSize, 0x10);
    }

    Object_140754700()
    {
        pVtbl = g_00000001417511C0;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n10 = 0;
    }

    const void* pVtbl;              // 0x00
    void* p08;                      // 0x08
    int n10;                        // 0x10
    int n14;                        // 0x14
    int n18;                        // 0x18
};

// 0x0000000140754700
// new of a 0x20-byte object from the default allocator, with every field zero.
Object_140754700* sub_0000000140754700()
{
    return new Object_140754700;
}
