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
extern const char g_0000000141645AF8[];   // 0x0000000141645AF8
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
extern const char g_0000000141718280[];   // 0x0000000141718280
struct LiteString_141329180
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    LiteString_141329180()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};
struct Object_141329180
{
    const void* pVtbl;
    LiteString_141329180 tUnknownFields;
    void* p30;
    void* p38;
    int n40;
    Object_141329180() : pVtbl(g_0000000141718280)
    {
        p30 = 0;
        p38 = 0;
        n40 = 0;
    }
};
struct RefCountObj_141329180
{
    const void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
    union { Object_141329180 tObject; };
    RefCountObj_141329180()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Object_141329180::Object_141329180();
    }
};
struct SharedPtr_141329180 { void* pObject; RefCountObj_141329180* pRep; };
// 0x0000000141329180
SharedPtr_141329180 sub_0000000141329180()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    RefCountObj_141329180* pRep = new (pMemory) RefCountObj_141329180;
    SharedPtr_141329180 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
