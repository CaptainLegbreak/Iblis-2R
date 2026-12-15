extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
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

extern const char g_00000001417CAC80[];   // 0x00000001417CAC80

struct MessageBase_141170780
{
    const void* pVtbl;   // 0x00
    void* p08;           // 0x08

    MessageBase_141170780() 
    {
        memset(&p08, 0, sizeof(p08));
    }
};

struct SubMessage_141170780 : MessageBase_141170780
{
    void* p10;           // 0x10
    int n18;             // 0x18
    bool b1C;            // 0x1C

    SubMessage_141170780()
    {
        pVtbl = g_00000001417CAC80;
        p10 = nullptr;
        n18 = 0;
        b1C = false;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};


struct Message_141170780
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x38 - 0x14];
    SubMessage_141170780* pSub;             // 0x38
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x0000000141170780
SubMessage_141170780* sub_0000000141170780(Message_141170780* pThis)
{
    pThis->nHasBits |= 0x10;
    if (pThis->pSub == 0)
        pThis->pSub = new SubMessage_141170780;
    return pThis->pSub;
}
