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
extern const char g_0000000141805248[];   // 0x0000000141805248
struct LiteString_1413B7510
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    LiteString_1413B7510()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};
struct Object_1413B7510
{
    const void* pVtbl;
    LiteString_1413B7510 tUnknownFields;
    void* p30;
    void* p38;
    int n40;
    Object_1413B7510() : pVtbl(g_0000000141805248)
    {
        p30 = 0;
        p38 = 0;
        n40 = 0;
    }
};
struct RefCountObj_1413B7510
{
    const void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
    union { Object_1413B7510 tObject; };
    RefCountObj_1413B7510()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_1413B7510::Object_1413B7510();
    }
};
struct SharedPtr_1413B7510 { void* pObject; RefCountObj_1413B7510* pRep; };
// 0x00000001413B7510
SharedPtr_1413B7510 sub_00000001413B7510()
{
    void* pMemory = GetAllocator()->Allocate(0x58, 0x10);
    RefCountObj_1413B7510* pRep = new (pMemory) RefCountObj_1413B7510;
    SharedPtr_1413B7510 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
