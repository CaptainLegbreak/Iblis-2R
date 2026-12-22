struct _RTL_SRWLOCK
{
    void* Ptr;
};
typedef struct _RTL_SRWLOCK RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

#include <new>
struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A31210() {}
    ErrorInfo_0000000140A31210(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IAllocator_140A241E0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ICommandList_140A241E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual int Close();   // 0x48
};
struct ID3D12Device_140A241E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual int CreateCommandList(unsigned int nNodeMask, int nType, void* pAllocator, void* pState, const void* pId, void** ppList);   // 0x60
};
struct sub_0000000140A15620Strc;
void sub_0000000140A5EE70(sub_0000000140A15620Strc* p, unsigned int result);   // 0x0000000140A5EE70
struct Object_140A2D400;
void sub_0000000140A2D400(Object_140A2D400* pThis);   // 0x0000000140A2D400
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern const char g_0000000141765F18[];   // 0x0000000141765F18
extern const char g_0000000141766690[];   // 0x0000000141766690
extern const char g_0000000141766228[];   // 0x0000000141766228

struct Tracker_140A241E0
{
    int nIndex;                                 // 0x00
    unsigned long long n08;                     // 0x08
    unsigned long long n10;                     // 0x10
    unsigned short w18;                         // 0x18
    void* pList;                                // 0x20
    IAllocator_140A241E0* pAllocator;           // 0x28
};
struct Context_140A241E0
{
    char pad00[0x10];
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
};
struct CopyCmdListDesc_140A241E0
{
    void* pPool;                                // 0x00
};
struct CopyCmdList_140A241E0;

struct Device_0000000140A31210
{
    void* pVtbl;                                // 0x00
    Context_140A241E0* pContext;                // 0x08
    IAllocator_140A241E0* pAllocator;           // 0x10
    char pad18[0x40 - 0x18];
    RTL_SRWLOCK tLock;                          // 0x40
    char pad48[0x68 - 0x48];
    ID3D12Device_140A241E0* pDevice;            // 0x68
    char pad70[0x390 - 0x70];
    IAllocator_140A241E0* pTrackers;            // 0x390
    char pad398[0x478 - 0x398];
    char tTrackers[0x4C0 - 0x478];              // 0x478
    void* pCopyAllocator;                       // 0x4C0
    char pad4C8[0xB90 - 0x4C8];
    unsigned int (*pfnCreate)(void* pList, void** ppNative);   // 0xB90
    char padB98[0xCA8 - 0xB98];
    char aErrors[0xD40 - 0xCA8];                // 0xCA8
    void* pMarkers;                             // 0xD40

    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A31210 CreateCopyCmdList(const CopyCmdListDesc_140A241E0* pDesc, CopyCmdList_140A241E0** ppList);

    void AttachMarkers(ICommandList_140A241E0* pList, void** ppNative)
    {
        if (pMarkers)
        {
            unsigned int (*pfn)(void*, void**) = pfnCreate;
            unsigned int nResult = pfn(pList, ppNative);
            if ((nResult & 0xFFF00000) == 0xBAD00000)
                sub_0000000140A5EE70((sub_0000000140A15620Strc*)aErrors, nResult);
        }
    }
};
struct Lock_140A241E0
{
    RTL_SRWLOCK* p;

    Lock_140A241E0(RTL_SRWLOCK* q) : p(q) { AcquireSRWLockExclusive(p); }
    ~Lock_140A241E0() { ReleaseSRWLockExclusive(p); }
};

struct CopyCmdList_140A241E0
{
    const void* pVtbl;                          // 0x00
    Context_140A241E0* pContext;                // 0x08
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18
    const void* pVtbl2;                         // 0x20
    Device_0000000140A31210* pDevice;           // 0x28
    ICommandList_140A241E0* pList;              // 0x30
    void* p38;                                  // 0x38
    void* p40;                                  // 0x40
    void* p48;                                  // 0x48
    bool b50;                                   // 0x50
    Tracker_140A241E0* pTracker;                // 0x58
    void* pNative;                              // 0x60
    void* pPool;                                // 0x68

    __forceinline void Construct(Device_0000000140A31210* pOwner)
    {
        Context_140A241E0* q = pOwner->pContext;
        pVtbl = g_00000001417320E0;
        pContext = q;
        p10 = q->p10;
        p18 = q->p18;
        pVtbl = g_0000000141765F18;
        pVtbl2 = g_0000000141766690;
        pDevice = pOwner;
        pList = nullptr;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        b50 = false;
        pTracker = nullptr;
        pPool = nullptr;
    }
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreateCommandList(RTL_SRWLOCK* pHeld)
    {
        Lock_140A241E0 tHeld(pHeld);
        int hResult = pDevice->pDevice->CreateCommandList(0, 3, pDevice->pCopyAllocator, nullptr, g_0000000141766228, (void**)&pList);
        if (hResult < 0)
        {
            ErrorInfo_0000000140A31210 tError = pDevice->sub_0000000140A222E0(hResult);
            new (&tError) ErrorInfo_0000000140A31210(sub_0000000140A15620(2, "pm_dx12::CopyCmdListImpl<struct pm_dx12::CopyCmdListTraits>::CreateCommandList", tError, "CreateCommandList Failed"));
            return tError;
        }
        pDevice->AttachMarkers(pList, &pNative);
        pList->Close();
        return ErrorInfo_0000000140A31210(0, 0, 0);
    }
};
// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A241E0
{
    F tFunc;
    bool bActive;

    Guard_140A241E0(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A241E0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateCopyCmdList: a copy command list with its D3D12 list made, closed and tracked.
// 0x0000000140A241E0
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateCopyCmdList(const CopyCmdListDesc_140A241E0* pDesc, CopyCmdList_140A241E0** ppList)
{
    CopyCmdList_140A241E0* pNew = static_cast<CopyCmdList_140A241E0*>(pAllocator->Allocate(sizeof(CopyCmdList_140A241E0), 8));
    pNew->Construct(this);
    auto tClean = [&]
    {
        if (pNew)
        {
            IAllocator_140A241E0* pFree = pAllocator;
            sub_0000000140A2D400((Object_140A2D400*)pNew);
            pFree->Free(pNew);
        }
    };
    Guard_140A241E0<decltype(tClean)> tGuard(tClean);
    pNew->pPool = pDesc->pPool;
    ErrorInfo_0000000140A31210 tInit = pNew->CreateCommandList(&tLock);
    if (tInit.nKind)
        return tInit;
    Device_0000000140A31210* pOwner = pNew->pDevice;
    IAllocator_140A241E0* pTrackers = pOwner->pTrackers;
    Tracker_140A241E0* pTracker = static_cast<Tracker_140A241E0*>(pTrackers->Allocate(sizeof(Tracker_140A241E0), 8));
    pTracker->nIndex = -1;
    pTracker->n08 = 0;
    pTracker->n10 = 0;
    pTracker->w18 = 0;
    pTracker->pAllocator = pTrackers;
    pTracker->pList = pOwner->tTrackers;
    pNew->pTracker = pTracker;
    *ppList = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
