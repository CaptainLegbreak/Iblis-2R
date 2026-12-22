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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void* operator new(unsigned long long, void* p) { return p; }
extern const char g_00000001417D59C8[];   // 0x00000001417D59C8

struct SubMessage_14125E7C0
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    void* pA;             // 0x18
    void* pB;             // 0x20
    int nC;               // 0x28

    SubMessage_14125E7C0()
    {
        pVtbl = g_00000001417D59C8;
        pMetadata = nullptr;
        pA = nullptr;
        pB = nullptr;
        nC = 0;
        dwHasBits = 0;
        nCachedSize = 0;
    }
};

struct Message_14125E7C0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x18 - 0x14];
    SubMessage_14125E7C0* pSubMessage;      // 0x18
};

// 0x000000014125E7C0
SubMessage_14125E7C0* sub_000000014125E7C0(Message_14125E7C0* pThis)
{
    pThis->dwHasBits |= 1;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14125E7C0 : nullptr;
    }
    return pThis->pSubMessage;
}
