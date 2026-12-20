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

extern const char g_0000000141751C30[];   // 0x0000000141751C30

// A generated message, 0x40 bytes, every field zeroed by its constructor.
struct SubMessage_140C82530
{
    const void* pVtbl;   // 0x00
    void* n08;
    void* n10;
    void* n18;
    void* n20;
    void* n28;
    void* n30;
    unsigned int n38;
    unsigned char pad3C[0x4];

    SubMessage_140C82530()
    {
        pVtbl = g_0000000141751C30;
        n08 = 0;
        n28 = 0;
        n30 = 0;
        n38 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_140C82530
{
    void* pVtbl;                            // 0x00
    unsigned char pad08[0x8];
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x3C];
    SubMessage_140C82530* pSub;                    // 0x50
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x0000000140C82530
SubMessage_140C82530* sub_0000000140C82530(Message_140C82530* pThis)
{
    pThis->nHasBits |= 0x20;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_140C82530;
    return pThis->pSub;
}
