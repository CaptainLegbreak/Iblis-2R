struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417CB630[];   // 0x00000001417CB630

// An object built by a factory: its vtable, then members that start out zero (0x88 bytes).
struct Object_0000000141185C40
{
    const void* pVtbl;   // 0x00
    void* n08;   // 0x08
    void* n10;   // 0x10
    void* n18;   // 0x18
    void* n20;   // 0x20
    void* n28;   // 0x28
    void* n30;   // 0x30
    void* n38;   // 0x38
    int n40;   // 0x40
    unsigned char pad44[0x4];
    void* n48;   // 0x48
    void* n50;   // 0x50
    int n58;   // 0x58
    unsigned char pad5C[0x4];
    void* n60;   // 0x60
    void* n68;   // 0x68
    int n70;   // 0x70
    unsigned char pad74[0x4];
    void* n78;   // 0x78
    void* n80;   // 0x80

    Object_0000000141185C40()
        : pVtbl(g_00000001417CB630)
    {
        n08 = 0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
        n58 = 0;
        n60 = 0;
        n68 = 0;
        n70 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n78 = 0;
        n80 = 0;
    }
    // Allocation through the default allocator; it returns null on failure.
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// Creates a new object (a factory's create).
// 0x0000000141185C40
Object_0000000141185C40* sub_0000000141185C40()
{
    return new Object_0000000141185C40;
}
