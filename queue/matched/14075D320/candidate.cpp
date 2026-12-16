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

extern const char g_0000000141752258[];   // 0x0000000141752258

// A generated message, 0x48 bytes, every field zeroed by its constructor.
struct SubMessage_14075D320
{
    const void* pVtbl;   // 0x00
    void* n08;
    void* n10;
    void* n18;
    void* n20;
    unsigned int n28;
    unsigned char pad2C[0x4];
    void* n30;
    void* n38;
    unsigned int n40;
    unsigned char pad44[0x4];

    SubMessage_14075D320()
    {
        pVtbl = g_0000000141752258;
        n08 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        n10 = 0;
        n30 = 0;
        n38 = 0;
        n40 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Message_14075D320
{
    void* pVtbl;                            // 0x00
    unsigned char pad08[0x8];
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x34];
    SubMessage_14075D320* pSub;                    // 0x48
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x000000014075D320
SubMessage_14075D320* sub_000000014075D320(Message_14075D320* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_14075D320;
    return pThis->pSub;
}
