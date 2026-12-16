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

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];

    ProtoString_1413B9650()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        aInline[0] = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_1411450E0
{
    char pad00[0x10];
    unsigned int aHasBits[1];
    char pad14[0x24];
    ProtoString_1413B9650* pString;
};

// 0x00000001411450E0
ProtoString_1413B9650* sub_00000001411450E0(Message_1411450E0* pThis)
{
    pThis->aHasBits[0] |= 0x20;
    if (pThis->pString == g_0000000141DEAF58)
    {
        pThis->pString = new (GetAllocator()->Allocate(sizeof(ProtoString_1413B9650), 0x10)) ProtoString_1413B9650();
    }
    return pThis->pString;
}
