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
extern void* g_000000014180BB18[];   // 0x000000014180BB18
struct LiteString_1414059E0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];
    LiteString_1414059E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
};
struct Object_1414059E0
{
    const void* pVtbl;
    LiteString_1414059E0 tUnknownFields;
    void* p30;
    void* p38;
    void* p40;
    int n48;
    Object_1414059E0() : pVtbl(g_000000014180BB18)
    {
        p30 = 0;
        p38 = 0;
        p40 = 0;
        n48 = 0;
    }
};
struct RefCountObj_1414059E0
{
    const void* pVtbl;
    volatile long nUses;
    volatile long nWeaks;
    union { Object_1414059E0 tObject; };
    RefCountObj_1414059E0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.Object_1414059E0::Object_1414059E0();
    }
};
struct SharedPtr_1414059E0 { void* pObject; RefCountObj_1414059E0* pRep; };
// 0x00000001414059E0
SharedPtr_1414059E0 sub_00000001414059E0()
{
    void* pMemory = GetAllocator()->Allocate(0x60, 0x10);
    RefCountObj_1414059E0* pRep = new (pMemory) RefCountObj_1414059E0;
    SharedPtr_1414059E0 tResult;
    tResult.pRep = pRep;
    tResult.pObject = &pRep->tObject;
    return tResult;
}
