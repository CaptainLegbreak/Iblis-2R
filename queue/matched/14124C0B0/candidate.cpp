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
extern char g_00000001417E5738[];   // 0x00000001417E5738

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

struct Object_14124CE40
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned char n18, n19, n1A, n1B;   // 0x18
    unsigned int n1C;

    Object_14124CE40()
    {
        pVtbl = g_00000001417E5738;
        n08 = 0;
        n10 = 0;
        n18 = 0;
        n19 = 0;
        n1A = 0;
        n1B = 0;
        n1C = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Owner_14124C0B0
{
    char aUnknown00[0x10];
    unsigned int nFlags;            // 0x10
    char aUnknown14[0x14];
    Object_14124CE40* pObject;      // 0x28

    Object_14124CE40* GetObject();
};

// Marks the owner and returns its object, creating it on the default allocator on first use.
// 0x000000014124C0B0
Object_14124CE40* Owner_14124C0B0::GetObject()
{
    nFlags |= 4;
    if (!pObject)
        pObject = new (GetAllocator()->Allocate(0x20, 0x10)) Object_14124CE40;
    return pObject;
}
