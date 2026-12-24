// pm_dx12 factory: allocates and constructs a 0x3A0-byte command object (two vtables), stores the caller's value in
// it and initialises it. On success gives it a 0x30-byte tracker from the device's allocator and returns it through
// the out pointer; on failure destroys and frees it and returns the error.
struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct IAllocator_1409B14D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Tracker_1409B14D0
{
    int nIndex;                             // 0x00
    char pad04[4];
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned short w18;                     // 0x18
    char pad1A[6];
    void* pList;                            // 0x20
    IAllocator_1409B14D0* pAllocator;       // 0x28
};

struct Device_1409B14D0
{
    char pad000[0x390];
    IAllocator_1409B14D0* pAllocator;       // 0x390
    char pad398[0x478 - 0x398];
    char tList[8];                          // 0x478
};

extern const char g_0000000141679870[];   // 0x0000000141679870
extern const char g_000000014167A6A8[];   // 0x000000014167A6A8

struct Factory_1409B14D0;
struct Object_1409B14D0
{
    const void* pVtbl;                      // 0x000
    char pad008[0x18];
    const void* pVtbl2;                     // 0x020
    Device_1409B14D0* pDevice;              // 0x028
    char pad030[0x28];
    Tracker_1409B14D0* pTracker;            // 0x058
    char pad060[0x398 - 0x60];
    unsigned long long nValue;              // 0x398

    void sub_00000001409C4730(Factory_1409B14D0* pFactory);   // 0x00000001409C4730
    ErrorInfo_00000001409BE600 sub_00000001409BE3E0();   // 0x00000001409BE3E0
    ErrorInfo_00000001409BE600 Init(const unsigned long long& tValue)
    {
        nValue = tValue;
        return sub_00000001409BE3E0();
    }
};
struct Object_1409BB1D0;
void sub_00000001409BB1D0(Object_1409BB1D0* pThis);   // 0x00000001409BB1D0

struct Factory_1409B14D0
{
    char pad00[0x10];
    IAllocator_1409B14D0* pAllocator;       // 0x10

    ErrorInfo_00000001409BE600 Create(const unsigned long long* pValue, Object_1409B14D0** ppOut);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B14D0
{
    F tFunc;
    bool bActive;

    Guard_1409B14D0(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B14D0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// 0x00000001409B14D0
ErrorInfo_00000001409BE600 Factory_1409B14D0::Create(const unsigned long long* pValue, Object_1409B14D0** ppOut)
{
    Object_1409B14D0* pObject = static_cast<Object_1409B14D0*>(pAllocator->Allocate(0x3A0, 8));
    pObject->sub_00000001409C4730(this);
    pObject->pVtbl = g_0000000141679870;
    pObject->nValue = 0;
    pObject->pVtbl2 = g_000000014167A6A8;
    auto tClean = [&]
    {
        if (pObject)
        {
            IAllocator_1409B14D0* pFree = pAllocator;
            sub_00000001409BB1D0((Object_1409BB1D0*)pObject);
            pFree->Free(pObject);
        }
    };
    Guard_1409B14D0<decltype(tClean)> tGuard(tClean);
    ErrorInfo_00000001409BE600 tInit = pObject->Init(*pValue);
    if (!tInit.nKind)
    {
        Device_1409B14D0* pDevice = pObject->pDevice;
        IAllocator_1409B14D0* pDeviceAllocator = pDevice->pAllocator;
        Tracker_1409B14D0* pTracker = static_cast<Tracker_1409B14D0*>(pDeviceAllocator->Allocate(0x30, 8));
        pTracker->nIndex = -1;
        pTracker->n08 = 0;
        pTracker->n10 = 0;
        pTracker->w18 = 0;
        pTracker->pAllocator = pDeviceAllocator;
        pTracker->pList = pDevice->tList;
        pObject->pTracker = pTracker;
        *ppOut = pObject;
        tGuard.Dismiss();
        return { 0, 0, 0 };
    }
    return tInit;
}
