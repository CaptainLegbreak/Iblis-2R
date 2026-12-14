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

extern const char g_00000001417EA0D8[];   // 0x00000001417EA0D8

#pragma pack(push, 4)
struct Sub_141271C90
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08
    int n10;                      // 0x10
    long long n14;                // 0x14
    int n1C;

    Sub_141271C90() : pVtbl(g_00000001417EA0D8), p08(0)
    {
        n14 = 0;
        n1C = 0;
        n10 = 0;
    }
};
#pragma pack(pop)

struct Message_141271C90
{
    char unk0x00[0x10];
    unsigned int nHasBits;        // 0x10
    char unk0x14[0x0C];
    Sub_141271C90* pSub;          // 0x20
};

// 0x0000000141271C90
Sub_141271C90* sub_0000000141271C90(Message_141271C90* pThis)
{
    pThis->nHasBits |= 0x2;
    if (!pThis->pSub)
    {
        void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_141271C90() : 0;
    }
    return pThis->pSub;
}
