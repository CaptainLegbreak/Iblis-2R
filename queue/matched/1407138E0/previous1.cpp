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
extern char g_0000000141751838[];   // 0x0000000141751838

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

struct Child_1407138E0
{
    const void* pVtbl;   // 0x00
    unsigned long long n08;   // 0x08
    unsigned long long n10;   // 0x10
    unsigned short n18;   // 0x18
    char pad1A[0x2];
    unsigned char n1C, n1D, n1E, n1F, n20, n21, n22, n23;   // 0x1C
    char pad24[0x4];

    Child_1407138E0()
    {
        pVtbl = g_0000000141751838;
        n08 = 0;
        n10 = 0;
        n18 = 0;
        n1C = 0;
        n1D = 0;
        n1E = 0;
        n1F = 0;
        n20 = 0;
        n21 = 0;
        n22 = 0;
        n23 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_1407138E0
{
    char unk0x00[0x10];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x58 - 0x14];
    Child_1407138E0* pChild;                // 0x58
};

// Marks the child field present and creates it on first use.
// 0x00000001407138E0
Child_1407138E0* sub_00000001407138E0(Message_1407138E0* pMessage)
{
    pMessage->nHasBits |= 0x100;
    if (!pMessage->pChild)
        pMessage->pChild = new (GetAllocator()->Allocate(0x28, 0x10)) Child_1407138E0;
    return pMessage->pChild;
}
