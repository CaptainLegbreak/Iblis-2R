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
extern const char g_000000014174CBD8[];   // 0x000000014174CBD8

struct SubMessage_14072F080
{
    const void* pVtbl;          // 0x00
    void* pMetadata;            // 0x08
    unsigned int dwHasBits;     // 0x10
    int nCachedSize;            // 0x14
    void* pA;                   // 0x18
    void* pB;                   // 0x20
    bool bC;                    // 0x28

    SubMessage_14072F080()
    {
        pVtbl = g_000000014174CBD8;
        pMetadata = nullptr;
        dwHasBits = 0;
        nCachedSize = 0;
        pA = nullptr;
        pB = nullptr;
        bC = false;
    }
};

struct Message_14072F080
{
    char pad00[0x10];
    unsigned int dwHasBits;                 // 0x10
    char pad14[0x20 - 0x14];
    SubMessage_14072F080* pSubMessage;      // 0x20
};

// 0x000000014072F080
SubMessage_14072F080* sub_000000014072F080(Message_14072F080* pThis)
{
    pThis->dwHasBits |= 2;
    if (!pThis->pSubMessage)
    {
        void* pMemory = GetAllocator()->Alloc(0x30, 0x10);
        pThis->pSubMessage = pMemory ? new (pMemory) SubMessage_14072F080 : nullptr;
    }
    return pThis->pSubMessage;
}
