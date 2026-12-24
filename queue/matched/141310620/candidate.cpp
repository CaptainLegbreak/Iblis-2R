struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

struct DefaultAllocator
{
    const void* pVtbl;
};

extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_14132B2C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[16];                   // 0x18

    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Msg_0000000141310620
{
    unsigned char aPad00[0x30];         // 0x00
    unsigned int nHasBits;              // 0x30
    unsigned int nPad34;                // 0x34
    ProtoString_14132B2C0* pStr;        // 0x38

    ProtoString_14132B2C0* MutableStr();
};

// 0x0000000141310620
ProtoString_14132B2C0* Msg_0000000141310620::MutableStr()
{
    nHasBits |= 2;
    if (pStr == g_0000000141CFBD30)
        pStr = new ProtoString_14132B2C0();
    return pStr;
}
