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
extern const char g_000000014171EE30[];   // 0x000000014171EE30
struct LiteString_1413769B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    LiteString_1413769B0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};
struct Object_1413769B0
{
    const void* pVtbl;
    LiteString_1413769B0 tUnknownFields;
    void* p30;
    void* p38;
    void* p40;
    Object_1413769B0() : pVtbl(g_000000014171EE30)
    {
        p30 = 0;
        p38 = 0;
        p40 = 0;
    }
};
struct RefCountObj_1413769B0
{
    const void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
    union { Object_1413769B0 tObject; };
    RefCountObj_1413769B0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141645AF8;
        tObject.Object_1413769B0::Object_1413769B0();
    }
};
struct SharedPtr_1413769B0 { void* pObject; RefCountObj_1413769B0* pRep; };
// 0x00000001413769B0
SharedPtr_1413769B0 sub_00000001413769B0()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    RefCountObj_1413769B0* pRep = new (pMemory) RefCountObj_1413769B0;
    SharedPtr_1413769B0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
