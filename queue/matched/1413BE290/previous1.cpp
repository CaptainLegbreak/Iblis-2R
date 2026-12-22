struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct LiteString_1413BE290
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1413BE290()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

extern const char g_0000000141805838[];   // 0x0000000141805838

struct Message_1413BE290
{
    const void* pVtbl;                         // 0x00
    LiteString_1413BE290 tUnknownFields;       // 0x08
    unsigned int aHasBits[1];                  // 0x30
    int nCachedSize;                           // 0x34
    bool b38;
    bool b39;
    unsigned char pad3A[0x6];
    Message_1413BE290()
        : pVtbl(g_0000000141805838)
    {
        SharedCtor();
    }
    void SharedCtor()
    {
        nCachedSize = 0;
        b38 = false;
        b39 = false;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_1413BE290
{
    unsigned char pad00[0x30];
    unsigned int nHasBits;   // 0x30
    unsigned char pad34[0x4];
    Message_1413BE290* pSub;   // 0x38
};

// mutable_ getter: marks the field present and builds the sub-message on first use.
// 0x00000001413BE290
Message_1413BE290* sub_00000001413BE290(Owner_1413BE290* pThis)
{
    pThis->nHasBits |= 1;
    if (pThis->pSub == 0)
        pThis->pSub = new Message_1413BE290;
    return pThis->pSub;
}
