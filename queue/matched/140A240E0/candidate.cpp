// pm_dx12 factory: allocates and constructs a 0x3A0-byte command object (two vtables), stores the caller's value in
// it and initialises it. On success gives it a 0x30-byte tracker from the device's allocator and returns it through
// the out pointer; on failure destroys and frees it and returns the error.
struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct IAllocator_140A240E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Tracker_140A240E0
{
    int nIndex;                             // 0x00
    char pad04[4];
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned short w18;                     // 0x18
    char pad1A[6];
    void* pList;                            // 0x20
    IAllocator_140A240E0* pAllocator;       // 0x28
};

struct Device_140A240E0
{
    char pad000[0x390];
    IAllocator_140A240E0* pAllocator;       // 0x390
    char pad398[0x478 - 0x398];
    char tList[8];                          // 0x478
};

extern const char g_0000000141766AD0[];   // 0x0000000141766AD0
extern const char g_00000001417678B8[];   // 0x00000001417678B8

struct Factory_140A240E0;
struct Object_140A240E0
{
    const void* pVtbl;                      // 0x000
    char pad008[0x18];
    const void* pVtbl2;                     // 0x020
    Device_140A240E0* pDevice;              // 0x028
    char pad030[0x28];
    Tracker_140A240E0* pTracker;            // 0x058
    char pad060[0x398 - 0x60];
    unsigned long long nValue;              // 0x398

    void sub_0000000140A37420(Factory_140A240E0* pFactory);   // 0x0000000140A37420
    ErrorInfo_0000000140A31210 sub_0000000140A30FF0();   // 0x0000000140A30FF0
    ErrorInfo_0000000140A31210 Init(const unsigned long long& tValue)
    {
        nValue = tValue;
        return sub_0000000140A30FF0();
    }
};
struct Object_140A2DDE0;
void sub_0000000140A2DDE0(Object_140A2DDE0* pThis);   // 0x0000000140A2DDE0

struct Factory_140A240E0
{
    char pad00[0x10];
    IAllocator_140A240E0* pAllocator;       // 0x10

    ErrorInfo_0000000140A31210 Create(const unsigned long long* pValue, Object_140A240E0** ppOut);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A240E0
{
    F tFunc;
    bool bActive;

    Guard_140A240E0(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A240E0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// 0x0000000140A240E0
ErrorInfo_0000000140A31210 Factory_140A240E0::Create(const unsigned long long* pValue, Object_140A240E0** ppOut)
{
    Object_140A240E0* pObject = static_cast<Object_140A240E0*>(pAllocator->Allocate(0x3A0, 8));
    pObject->sub_0000000140A37420(this);
    pObject->pVtbl = g_0000000141766AD0;
    pObject->nValue = 0;
    pObject->pVtbl2 = g_00000001417678B8;
    auto tClean = [&]
    {
        if (pObject)
        {
            IAllocator_140A240E0* pFree = pAllocator;
            sub_0000000140A2DDE0((Object_140A2DDE0*)pObject);
            pFree->Free(pObject);
        }
    };
    Guard_140A240E0<decltype(tClean)> tGuard(tClean);
    ErrorInfo_0000000140A31210 tInit = pObject->Init(*pValue);
    if (!tInit.nKind)
    {
        Device_140A240E0* pDevice = pObject->pDevice;
        IAllocator_140A240E0* pDeviceAllocator = pDevice->pAllocator;
        Tracker_140A240E0* pTracker = static_cast<Tracker_140A240E0*>(pDeviceAllocator->Allocate(0x30, 8));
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
