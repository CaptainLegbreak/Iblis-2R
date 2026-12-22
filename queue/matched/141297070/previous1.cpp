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

extern const char g_00000001417CB230[];   // 0x00000001417CB230

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern const char g_00000001417EA0D8[];   // 0x00000001417EA0D8

struct SubMessage_141297070
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned char aHasBits[4];              // 0x10
    unsigned int nCachedSize;               // 0x14
    unsigned int nValue;                    // 0x18
    unsigned char aValue1C[4];              // 0x1C

    SubMessage_141297070()
        : pVtbl(g_00000001417EA0D8), pMetadata(0)
    {
        nCachedSize = 0;
        nValue = 0;
        aValue1C[0] = 0;
        aValue1C[1] = 0;
        aValue1C[2] = 0;
        aValue1C[3] = 0;
        aHasBits[0] = 0;
        aHasBits[1] = 0;
        aHasBits[2] = 0;
        aHasBits[3] = 0;
    }
};

struct Message_141297070
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned char pad14[0x28 - 0x14];
    SubMessage_141297070* pSub;             // 0x28
};

// Generated mutable_ accessor: marks the field present and creates the sub-message on first use.
// 0x0000000141297070
SubMessage_141297070* sub_0000000141297070(Message_141297070* pThis)
{
    pThis->nHasBits |= 4;
    if (pThis->pSub == 0)
        pThis->pSub = new (GetAllocator()->Allocate(0x20, 0x10)) SubMessage_141297070;
    return pThis->pSub;
}
