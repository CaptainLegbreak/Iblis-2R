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
extern void* g_00000001417CAB10[];   // 0x00000001417CAB10

struct SubMessage_1412525C0
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    void* pA;             // 0x18
    void* pB;             // 0x20

    SubMessage_1412525C0()
    {
        pVtbl = g_00000001417CAB10;
        pMetadata = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        pA = nullptr;
        pB = nullptr;
    }
};

struct Message_1412525C0
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x68 - 0x14];
    SubMessage_1412525C0* pSubMessage;      // 0x68
};

// 0x00000001412525C0
SubMessage_1412525C0* sub_00000001412525C0(Message_1412525C0* pThis)
{
    pThis->dwHasBits |= 0x100;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_1412525C0 : nullptr;
    }
    return pThis->pSubMessage;
}
