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
extern const char g_00000001417F0ED0[];   // 0x00000001417F0ED0

struct SubMessage_1411B4B30
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    bool bA;              // 0x18
    bool bB;              // 0x19

    SubMessage_1411B4B30() : pVtbl(g_00000001417F0ED0), pMetadata(0)
    {
        nCachedSize = 0;
        dwHasBits = 0;
        bA = true;
        bB = true;
    }
};

struct Message_1411B4B30
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x48 - 0x14];
    SubMessage_1411B4B30* pSubMessage;      // 0x48
};

// 0x00000001411B4B30
SubMessage_1411B4B30* sub_00000001411B4B30(Message_1411B4B30* pThis)
{
    pThis->dwHasBits |= 0x80;
    if (!pThis->pSubMessage)
    {
        pThis->pSubMessage = new (GetAllocator()->Alloc(0x20, 0x10)) SubMessage_1411B4B30;
    }
    return pThis->pSubMessage;
}
