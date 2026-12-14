// Returns the sub-message for writing: marks it present and creates an empty one from the default allocator when
// the message has none yet.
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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

extern char g_00000001417E5900[];   // 0x00000001417E5900

struct Sub_000000014124BF90
{
    Sub_000000014124BF90() : pVtbl(g_00000001417E5900), pMetadata(0)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        nValue = 0;
    }

    const void* pVtbl;      // 0x00
    void* pMetadata;        // 0x08
    unsigned aHasBits[1];   // 0x10
    int nCachedSize;        // 0x14
    void* p18;              // 0x18
    int nValue;             // 0x20
};

struct Msg_000000014124BF90
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    char unk0x18[0x28 - 0x18];
    Sub_000000014124BF90* pSub;         // 0x28
};

// 0x000000014124BF90
Sub_000000014124BF90* sub_000000014124BF90(Msg_000000014124BF90* pThis)
{
    pThis->aHasBits[0] |= 4;
    if (!pThis->pSub)
        pThis->pSub = new (GetAllocator()->Alloc(0x28, 0x10)) Sub_000000014124BF90();
    return pThis->pSub;
}
