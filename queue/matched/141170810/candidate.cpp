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

extern const char g_00000001417CBAB8[];   // 0x00000001417CBAB8

// A generated message, 0x28 bytes, every field zeroed by its constructor.
struct SubMessage_141170810
{
    const void* pVtbl;   // 0x00
    void* n08;
    unsigned int n10;
    unsigned int n14;
    unsigned int n18;
    unsigned int n1C;
    unsigned int n20;
    unsigned int n24;

    SubMessage_141170810()
    {
        pVtbl = g_00000001417CBAB8;
        n08 = 0;
        n14 = 0;
        n18 = 0;
        n1C = 0;
        n20 = 0;
        n24 = 0;
        n10 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_141170810
{
    void* pVtbl;                            // 0x00
    unsigned char pad08[0x8];
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x2C];
    SubMessage_141170810* pSub;                    // 0x40
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x0000000141170810
SubMessage_141170810* sub_0000000141170810(Message_141170810* pThis)
{
    pThis->nHasBits |= 0x20;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_141170810;
    return pThis->pSub;
}
