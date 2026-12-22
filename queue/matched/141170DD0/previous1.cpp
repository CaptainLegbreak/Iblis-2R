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

extern const char g_00000001417CB630[];   // 0x00000001417CB630

// A generated message, 0x88 bytes, every field zeroed by its constructor.
struct SubMessage_141170DD0
{
    const void* pVtbl;   // 0x00
    void* n08;
    void* n10;
    void* n18;
    void* n20;
    void* n28;
    void* n30;
    void* n38;
    unsigned int n40;
    unsigned char pad44[0x4];
    void* n48;
    void* n50;
    unsigned int n58;
    unsigned char pad5C[0x4];
    void* n60;
    void* n68;
    unsigned int n70;
    unsigned char pad74[0x4];
    void* n78;
    void* n80;

    SubMessage_141170DD0()
    {
        pVtbl = g_00000001417CB630;
        n08 = 0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
        n48 = 0;
        n50 = 0;
        n58 = 0;
        n60 = 0;
        n68 = 0;
        n70 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n78 = 0;
        n80 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_141170DD0
{
    void* pVtbl;                            // 0x00
    unsigned char pad08[0x8];
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x4];
    SubMessage_141170DD0* pSub;                    // 0x18
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x0000000141170DD0
SubMessage_141170DD0* sub_0000000141170DD0(Message_141170DD0* pThis)
{
    pThis->nHasBits |= 0x1;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_141170DD0;
    return pThis->pSub;
}
