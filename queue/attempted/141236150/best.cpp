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

extern const char g_00000001417E2A40[];   // 0x00000001417E2A40

struct Sub_141236150
{
    const void* pVtbl;          // 0x00
    void* p08;                  // 0x08
    void* p10;                  // 0x10
    void* p18;                  // 0x18
    int n20;                    // 0x20
    unsigned short w24;         // 0x24
    bool b26;                   // 0x26

    Sub_141236150()
        : pVtbl(g_00000001417E2A40), p08(0), p10(0), p18(0), n20(0), w24(0), b26(false)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};



struct Message_141236150
{
    const void* pVtbl;          // 0x00
    char pad08[0x08];
    unsigned int aHasBits[1];   // 0x10
    char pad14[0x0C];
    Sub_141236150* p20;         // 0x20
};

// 0x0000000141236150
Sub_141236150* sub_0000000141236150(Message_141236150* pThis)
{
    pThis->aHasBits[0] |= 4;
    if (pThis->p20 == 0)
        pThis->p20 = new Sub_141236150;
    return pThis->p20;
}
