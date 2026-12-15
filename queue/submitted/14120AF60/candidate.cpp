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

extern const char g_00000001417CBEE8[];   // 0x00000001417CBEE8

// A generated message, 0x70 bytes, every field zeroed by its constructor.
struct SubMessage_14120AF60
{
    const void* pVtbl;   // 0x00
    void* n08;
    unsigned int n10;
    unsigned int n14;
    unsigned int n18;
    unsigned int n1C;
    void* n20;
    void* n28;
    unsigned int n30;
    unsigned char pad34[0x4];
    void* n38;
    void* n40;
    unsigned int n48;
    unsigned char pad4C[0x4];
    void* n50;
    void* n58;
    void* n60;
    unsigned int n68;
    unsigned char pad6C[0x4];

    SubMessage_14120AF60()
    {
        pVtbl = g_00000001417CBEE8;
        n08 = 0;
        n20 = 0;
        n28 = 0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n58 = 0;
        n60 = 0;
        n68 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n50 = 0;
        n10 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_14120AF60
{
    void* pVtbl;                            // 0x00
    unsigned char pad08[0x8];
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x1C];
    SubMessage_14120AF60* pSub;                    // 0x30
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x000000014120AF60
SubMessage_14120AF60* sub_000000014120AF60(Message_14120AF60* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_14120AF60;
    return pThis->pSub;
}
