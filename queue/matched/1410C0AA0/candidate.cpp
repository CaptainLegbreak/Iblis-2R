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
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];

    ProtoString_14132B2C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_1410C0AA0
{
    char pad00[0x10];
    unsigned int aHasBits[1];
    char pad14[0x24];
    ProtoString_14132B2C0* pString;
};

// 0x00000001410C0AA0
ProtoString_14132B2C0* sub_00000001410C0AA0(Message_1410C0AA0* pThis)
{
    pThis->aHasBits[0] |= 0x20;
    if (pThis->pString == g_0000000141CFBD30)
    {
        pThis->pString = new (GetAllocator()->Allocate(sizeof(ProtoString_14132B2C0), 0x10)) ProtoString_14132B2C0();
    }
    return pThis->pString;
}
