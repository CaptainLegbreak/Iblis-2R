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

extern const char g_00000001417F0F68[];   // 0x00000001417F0F68

struct SubMessage_1411B4D20
{
    const void* pVtbl;   // 0x00
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    unsigned int n38;

    SubMessage_1411B4D20()
    {
        pVtbl = g_00000001417F0F68;
        p08 = 0;
        p10 = 0;
        p20 = 0;
        p18 = 0;
        p28 = 0;
        p30 = 0;
        n38 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_1411B4D20
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x18 - 0x14];
    SubMessage_1411B4D20* pSub;             // 0x18
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x00000001411B4D20
SubMessage_1411B4D20* sub_00000001411B4D20(Message_1411B4D20* pThis)
{
    pThis->nHasBits |= 1;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_1411B4D20;
    return pThis->pSub;
}
