struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct IAllocator_1409B12F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_0000000141679510[];   // 0x0000000141679510
extern const char g_0000000141678D78[];   // 0x0000000141678D78

struct Factory_1409B12F0;
struct Object_1409B12F0
{
    const void* pVtbl;                      // 0x000
    char pad008[0x18];
    const void* pVtbl2;                     // 0x020
    char pad028[0xC0 - 0x28];
    int nC0;                                // 0x0C0
    char pad0C4[0xF0 - 0xC4];
    int nF0;                                // 0x0F0
    char pad0F4[0x3B8 - 0xF4];

    void sub_00000001409C5980(Factory_1409B12F0* pFactory);   // 0x00000001409C5980
    ErrorInfo_00000001409BE600 sub_00000001409C2D00();   // 0x00000001409C2D00
    void sub_00000001409C5D00();   // 0x00000001409C5D00
    void sub_00000001409C0750();   // 0x00000001409C0750

    __forceinline void Construct(Factory_1409B12F0* pFactory)
    {
        sub_00000001409C5980(pFactory);
        pVtbl = g_0000000141679510;
        pVtbl2 = g_0000000141678D78;
    }
    __forceinline void Destroy()
    {
        pVtbl = g_0000000141679510;
        pVtbl2 = g_0000000141678D78;
        sub_00000001409C5D00();
        sub_00000001409C0750();
    }
};
struct Desc_1409B12F0
{
    int n0;                                 // 0x00
    int n4;                                 // 0x04
    int n8;                                 // 0x08
};

struct Factory_1409B12F0
{
    char pad00[0x10];
    IAllocator_1409B12F0* pAllocator;       // 0x10

    ErrorInfo_00000001409BE600 Create(const Desc_1409B12F0* pDesc, Object_1409B12F0** ppOut);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B12F0
{
    F tFunc;
    bool bActive;

    Guard_1409B12F0(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B12F0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12 factory: makes a 0x3B8-byte object and initialises it. On success takes over two values of the description
// and hands the object out; on failure destroys and frees it and returns the error.
// 0x00000001409B12F0
ErrorInfo_00000001409BE600 Factory_1409B12F0::Create(const Desc_1409B12F0* pDesc, Object_1409B12F0** ppOut)
{
    Object_1409B12F0* pObject = static_cast<Object_1409B12F0*>(pAllocator->Allocate(sizeof(Object_1409B12F0), 8));
    pObject->Construct(this);
    auto tClean = [&]
    {
        if (pObject)
        {
            IAllocator_1409B12F0* pFree = pAllocator;
            pObject->Destroy();
            pFree->Free(pObject);
        }
    };
    Guard_1409B12F0<decltype(tClean)> tGuard(tClean);
    ErrorInfo_00000001409BE600 tInit = pObject->sub_00000001409C2D00();
    if (!tInit.nKind)
    {
        pObject->nC0 = pDesc->n8;
        pObject->nF0 = pDesc->n4;
        *ppOut = pObject;
        tGuard.Dismiss();
        return { 0, 0, 0 };
    }
    return tInit;
}
