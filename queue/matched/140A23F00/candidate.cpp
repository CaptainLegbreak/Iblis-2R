struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct IAllocator_140A23F00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern const char g_0000000141766740[];   // 0x0000000141766740
extern const char g_0000000141765F88[];   // 0x0000000141765F88

struct Factory_140A23F00;
struct Object_140A23F00
{
    const void* pVtbl;                      // 0x000
    char pad008[0x18];
    const void* pVtbl2;                     // 0x020
    char pad028[0xC0 - 0x28];
    int nC0;                                // 0x0C0
    char pad0C4[0xF0 - 0xC4];
    int nF0;                                // 0x0F0
    char pad0F4[0x3B8 - 0xF4];

    void sub_0000000140A38670(Factory_140A23F00* pFactory);   // 0x0000000140A38670
    ErrorInfo_0000000140A31210 sub_0000000140A359F0();   // 0x0000000140A359F0
    void sub_0000000140A389F0();   // 0x0000000140A389F0
    void sub_0000000140A333B0();   // 0x0000000140A333B0

    __forceinline void Construct(Factory_140A23F00* pFactory)
    {
        sub_0000000140A38670(pFactory);
        pVtbl = g_0000000141766740;
        pVtbl2 = g_0000000141765F88;
    }
    __forceinline void Destroy()
    {
        pVtbl = g_0000000141766740;
        pVtbl2 = g_0000000141765F88;
        sub_0000000140A389F0();
        sub_0000000140A333B0();
    }
};
struct Desc_140A23F00
{
    int n0;                                 // 0x00
    int n4;                                 // 0x04
    int n8;                                 // 0x08
};

struct Factory_140A23F00
{
    char pad00[0x10];
    IAllocator_140A23F00* pAllocator;       // 0x10

    ErrorInfo_0000000140A31210 Create(const Desc_140A23F00* pDesc, Object_140A23F00** ppOut);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A23F00
{
    F tFunc;
    bool bActive;

    Guard_140A23F00(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A23F00()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12 factory: makes a 0x3B8-byte object and initialises it. On success takes over two values of the description
// and hands the object out; on failure destroys and frees it and returns the error.
// 0x0000000140A23F00
ErrorInfo_0000000140A31210 Factory_140A23F00::Create(const Desc_140A23F00* pDesc, Object_140A23F00** ppOut)
{
    Object_140A23F00* pObject = static_cast<Object_140A23F00*>(pAllocator->Allocate(sizeof(Object_140A23F00), 8));
    pObject->Construct(this);
    auto tClean = [&]
    {
        if (pObject)
        {
            IAllocator_140A23F00* pFree = pAllocator;
            pObject->Destroy();
            pFree->Free(pObject);
        }
    };
    Guard_140A23F00<decltype(tClean)> tGuard(tClean);
    ErrorInfo_0000000140A31210 tInit = pObject->sub_0000000140A359F0();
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
