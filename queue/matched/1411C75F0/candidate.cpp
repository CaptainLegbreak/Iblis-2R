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

extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

inline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}

extern char g_00000001416F82D8[];   // 0x00000001416F82D8

struct Sub_00000001411C75F0
{
    Sub_00000001411C75F0() : pVtbl(g_00000001416F82D8), pMetadata(0)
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

struct Msg_00000001411C75F0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    char unk0x18[0x28 - 0x18];
    Sub_00000001411C75F0* pSub;         // 0x28
};

// 0x00000001411C75F0
Sub_00000001411C75F0* sub_00000001411C75F0(Msg_00000001411C75F0* pThis)
{
    pThis->aHasBits[0] |= 4;
    if (!pThis->pSub)
        pThis->pSub = new (GetAllocator()->Alloc(0x28, 0x10)) Sub_00000001411C75F0();
    return pThis->pSub;
}
