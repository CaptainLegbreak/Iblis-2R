// Returns the message's sub-message at 0x20, creating an empty one on the default heap first when it has none;
// marks the field present.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_000000014174B068[];   // 0x000000014174B068

struct Sub_140078720
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08
    void* p10;                    // 0x10
    void* p18;                    // 0x18
    bool b20;                     // 0x20

    Sub_140078720() : pVtbl(g_000000014174B068), p08(0), p10(0), p18(0), b20(false)
    {
    }
};

struct Message_140078720
{
    char unk0x00[0x10];
    unsigned int nHasBits;        // 0x10
    char unk0x14[0x0C];
    Sub_140078720* pSub;          // 0x20
};

// 0x0000000140078720
Sub_140078720* sub_0000000140078720(Message_140078720* pThis)
{
    pThis->nHasBits |= 2;
    if (!pThis->pSub)
    {
        void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_140078720() : 0;
    }
    return pThis->pSub;
}
