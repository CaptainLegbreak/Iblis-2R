inline void* operator new(unsigned long long nSize, void* pWhere) noexcept { return pWhere; }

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
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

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

struct Child_140C356E0
{
    const void* pVtbl;                          // 0x00
    void* p08;                                  // 0x08
    int n10;                                    // 0x10
    int n14;                                    // 0x14
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C

    Child_140C356E0()
    {
        pVtbl = g_00000001417CBD98;
        p08 = 0;
        n14 = 0;
        n18 = 0;
        n10 = 0;
    }
};

struct Owner_140C356E0
{
    char aUnk00[0x10];                          // 0x00
    unsigned int nFlags;                        // 0x10
    Child_140C356E0* pChild;                    // 0x18

    Child_140C356E0* GetChild();
};

// Sets the flag bit and creates the child object on first use.
// 0x0000000140C356E0
Child_140C356E0* Owner_140C356E0::GetChild()
{
    nFlags |= 1;
    if (!pChild)
        pChild = new (GetAllocator()->Allocate(0x20, 0x10)) Child_140C356E0;
    return pChild;
}
