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

extern const char g_00000001417CB230[];   // 0x00000001417E5738

struct SubMessage_14120B5B0
{
    const void* pVtbl;   // 0x00
    void* p08;
    void* p10;
    void* p18;

    SubMessage_14120B5B0()
        : pVtbl(g_00000001417CB230), p08(0), p10(0), p18(0)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_14120B5B0
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x20 - 0x14];
    SubMessage_14120B5B0* pSub;             // 0x20
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x000000014124C020
SubMessage_14120B5B0* sub_000000014124C020(Message_14120B5B0* pThis)
{
    pThis->nHasBits |= 2;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_14120B5B0;
    return pThis->pSub;
}
