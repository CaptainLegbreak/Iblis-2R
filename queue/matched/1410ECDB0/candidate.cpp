// A mutable accessor: sets the field's has-bit and creates the sub-message on first use.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void* operator new(unsigned long long, void* p) { return p; }
extern const char g_00000001416DE9C8[];   // 0x00000001416DE9C8

struct SubMessage_1410ECDB0
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    int nA;                     // 0x18
    int nB;                     // 0x1C
    int nC;                     // 0x20
    int nD;                     // 0x24

    SubMessage_1410ECDB0()
    {
        pVtbl = g_00000001416DE9C8;
        pMetadata = nullptr;
        nCachedSize = 0;
        nA = 0;
        nB = 0;
        nC = 0;
        nD = 0;
        dwHasBits = 0;
    }
};

struct Message_1410ECDB0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x20 - 0x14];
    SubMessage_1410ECDB0* pSubMessage;      // 0x20
};

// 0x00000001410ECDB0
SubMessage_1410ECDB0* sub_00000001410ECDB0(Message_1410ECDB0* pThis)
{
    pThis->dwHasBits |= 2;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_1410ECDB0 : nullptr;
    }
    return pThis->pSubMessage;
}
