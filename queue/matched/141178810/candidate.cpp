struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
extern char g_00000001417CBEE8[];   // 0x00000001417CBEE8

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

// Three-field array header (begin, end, capacity) zeroed by its constructor.
struct Array_141178810
{
    void* pBegin;         // 0x00
    void* pEnd;           // 0x08
    int nCapacity;        // 0x10

    Array_141178810() : pBegin(nullptr), pEnd(nullptr), nCapacity(0) {}
};

struct Object_141178810
{
    const void* pVtbl;          // 0x00
    unsigned long long n08;     // 0x08
    unsigned int n10;           // 0x10
    unsigned int n14;           // 0x14
    unsigned int n18;           // 0x18
    unsigned int n1C;           // 0x1C
    Array_141178810 tArray20;   // 0x20
    Array_141178810 tArray38;   // 0x38
    unsigned long long n50;     // 0x50
    Array_141178810 tArray58;   // 0x58

    Object_141178810() : pVtbl(g_00000001417CBEE8), n08(0)
    {
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n50 = 0;
        n10 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

// Allocates and constructs a 0x70-byte object from the default allocator.
// 0x0000000141178810
Object_141178810* sub_0000000141178810()
{
    return new (GetAllocator()->Allocate(0x70, 0x10)) Object_141178810;
}
