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
extern char g_00000001417E1778[];   // 0x00000001417E1778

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

struct Object_14122A130
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned char n18, n19, n1A, n1B;   // 0x18
    unsigned int n1C;

    Object_14122A130()
    {
        pVtbl = g_00000001417E1778;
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

struct Owner_1410F7FE0
{
    char aUnknown00[0x10];
    unsigned int nFlags;            // 0x10
    unsigned int nUnknown14;        // 0x14
    Object_14122A130* pObject;      // 0x18

    Object_14122A130* GetObject();
};

// Marks the owner and returns its object, creating it on the default allocator on first use.
// 0x00000001410F7FE0
Object_14122A130* Owner_1410F7FE0::GetObject()
{
    nFlags |= 1;
    if (!pObject)
        pObject = new (GetAllocator()->Allocate(0x20, 0x10)) Object_14122A130;
    return pObject;
}
