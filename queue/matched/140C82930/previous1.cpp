// Returns the message's sub-message at 0x70, creating an empty one on the default heap first when it has none;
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

extern const char g_00000001417511C0[];   // 0x00000001417511C0

#pragma pack(push, 4)
struct Sub_140C82930
{
    const void* pVtbl;            // 0x00
    void* p08;                    // 0x08
    int n10;                      // 0x10
    long long n14;                // 0x14
    int n1C;

    Sub_140C82930() : pVtbl(g_00000001417511C0), p08(0)
    {
        n14 = 0;
        n10 = 0;
    }
};
#pragma pack(pop)

struct Message_140C82930
{
    char unk0x00[0x10];
    unsigned int nHasBits;        // 0x10
    char unk0x14[0x5C];
    Sub_140C82930* pSub;          // 0x70
};

// 0x0000000140C82930
Sub_140C82930* sub_0000000140C82930(Message_140C82930* pThis)
{
    pThis->nHasBits |= 0x200;
    if (!pThis->pSub)
    {
        void* pMemory = GetAllocator()->Alloc(0x20, 0x10);
        pThis->pSub = pMemory ? new (pMemory) Sub_140C82930() : 0;
    }
    return pThis->pSub;
}
