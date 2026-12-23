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
extern const char g_00000001417320F0[];   // 0x00000001417320F0
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern const char g_000000014180BC38[];   // 0x000000014180BC38
struct LiteString_141405B90
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    LiteString_141405B90()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};
struct Object_141405B90
{
    const void* pVtbl;
    LiteString_141405B90 tUnknownFields;
    void* p30;
    void* p38;
    void* p40;
    Object_141405B90() : pVtbl(g_000000014180BC38)
    {
        p30 = 0;
        p38 = 0;
        p40 = 0;
    }
};
struct RefCountObj_141405B90
{
    const void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
    union { Object_141405B90 tObject; };
    RefCountObj_141405B90()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_141405B90::Object_141405B90();
    }
};
struct SharedPtr_141405B90 { void* pObject; RefCountObj_141405B90* pRep; };
// 0x0000000141405B90
SharedPtr_141405B90 sub_0000000141405B90()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    RefCountObj_141405B90* pRep = new (pMemory) RefCountObj_141405B90;
    SharedPtr_141405B90 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
