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
extern void* g_00000001416F4268[];   // 0x00000001416F4268

struct SubMessage_1411A6BE0
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    void* pA;             // 0x18
    void* pB;             // 0x20
    int nC;               // 0x28

    SubMessage_1411A6BE0()
    {
        pVtbl = (const char*)g_00000001416F4268;
        pMetadata = nullptr;
        pA = nullptr;
        pB = nullptr;
        nC = 0;
        dwHasBits = 0;
        nCachedSize = 0;
    }
};

struct Message_1411A6BE0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x18 - 0x14];
    SubMessage_1411A6BE0* pSubMessage;      // 0x18
};

// 0x00000001411A6BE0
SubMessage_1411A6BE0* sub_00000001411A6BE0(Message_1411A6BE0* pThis)
{
    pThis->dwHasBits |= 1;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_1411A6BE0 : nullptr;
    }
    return pThis->pSubMessage;
}
