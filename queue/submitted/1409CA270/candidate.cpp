// The queues of a D3D11 device: sorts the asked-for queues by kind, puts all of them in one block of memory and
// starts each.
#include <atomic>
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_1409D5910(Error_1409D5910* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = 0;
        break;
    case (long)0x8007000E:
        pError->nCode = 2;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    case (long)0x887A0001:
    case (long)0x887A0005:
    case (long)0x887A0006:
    case (long)0x887A0007:
    case (long)0x887A0020:
        pError->nCode = 3;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    default:
        pError->nCode = 1;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    }
}
inline Error_1409D5910 MakeError_1409D5910(long hResult)
{
    Error_1409D5910 tError;
    SetError_1409D5910(&tError, hResult);
    return tError;
}

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern const char g_000000014167C2C0[];   // 0x000000014167C2C0
extern const char g_000000014167BB28[];   // 0x000000014167BB28
extern const char g_000000014167C278[];   // 0x000000014167C278
extern const char g_000000014167C660[];   // 0x000000014167C660
extern const char g_000000014167C6A8[];   // 0x000000014167C6A8
extern const char g_000000014167CB80[];   // 0x000000014167CB80

struct Query_1409CA270;
// D3D11_QUERY_DESC
struct D3D11_QUERY_DESC_1409CA270
{
    int Query;                          // 0x00 (D3D11_QUERY_EVENT = 0)
    unsigned int MiscFlags;             // 0x04
};

struct CD3D11_QUERY_DESC_1409CA270 : D3D11_QUERY_DESC_1409CA270
{
    explicit CD3D11_QUERY_DESC_1409CA270(int nQuery, unsigned int nFlags = 0)
    {
        Query = nQuery;
        MiscFlags = nFlags;
    }
};

struct Unknown_1409CA270
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ID3D11Device_1409CA270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual long CreateQuery(const D3D11_QUERY_DESC_1409CA270* pQueryDesc, Query_1409CA270** ppQuery);   // 0xC0
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();   // 0x138
};

struct ID3D11DeviceContext_1409CA270
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void End(Query_1409CA270* pAsync);   // 0xE0
};

struct QueueDesc_1409CA270
{
    int nType;                          // 0x00: 0 graphics, 1 compute, 2 copy
    char unk04[0x0C];
};

struct Device_1409CA270;
struct DeviceBase_1409CA270
{
    char unk00[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x10
    void* p18;
};

// What every queue starts with
struct CmdQueueBase_1409CA270
{
    const void* pVtbl;                  // 0x00
    DeviceBase_1409CA270* pBase;              // 0x08
    IAllocator_415AEB00* pAllocator;    // 0x10
    void* p18;

    CmdQueueBase_1409CA270(DeviceBase_1409CA270* p, const void* pVtblDerived)
    {
        pVtbl = g_0000000141645A60;
        pBase = p;
        pAllocator = p->pAllocator;
        p18 = p->p18;
        pVtbl = pVtblDerived;
    }
};

struct Array_1409CA270
{
    void* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;
    Array_1409CA270() : pData(nullptr), nCount(0), nCapacity(0)
    {
        // non-original: a loop that runs once and does nothing, it only settles the order of the stores
        for (int nOnce = 1; nOnce; --nOnce) {}
    }
};

struct Range_1409CA270
{
    unsigned int nCount;
    void* pData;
    Range_1409CA270() : nCount(0), pData(nullptr) {}
};

struct Pair_1409CA270
{
    void* p00;
    void* p08;
    Pair_1409CA270() : p00(nullptr), p08(nullptr) {}
};

// pm_dx11::CmdQueueImpl<CmdQueueTraits>
struct GraphicsQueue_1409CA270 : CmdQueueBase_1409CA270
{
    ID3D11DeviceContext_1409CA270* pContext = nullptr;   // 0x20
    void* pAnnotation = nullptr;        // 0x28
    Unknown_1409CA270* p30 = nullptr;
    int nType;                          // 0x38
    Device_1409CA270* pDevice;                // 0x40
    void* p48 = nullptr;
    long nId = ++*(std::atomic<int>*)&g_0000000141C1DD88;   // 0x50
    Query_1409CA270* pQuery = nullptr;        // 0x58
    Range_1409CA270 t60;
    Array_1409CA270 t70;
    Pair_1409CA270 t88;
    void* p98;
    Array_1409CA270 tA0;
    Array_1409CA270 tB8;
    unsigned short nD0;
    int nD4;

    GraphicsQueue_1409CA270(DeviceBase_1409CA270* pOwnerBase, Device_1409CA270* pOwner) : CmdQueueBase_1409CA270(pOwnerBase, g_000000014167C2C0), pDevice(pOwner)
    {
        pVtbl = g_000000014167BB28;
        nD0 = 0;
        nD4 = 0;
    }

    Error_1409D5910 Start(const QueueDesc_1409CA270* pDesc);   // 0x00000001409D5C20
    // iblis: differs this unit's own view of the same queue
};

// pm_dx11::CmdQueueImpl<ComputeCmdQueueTraits>
struct ComputeQueue_1409CA270 : CmdQueueBase_1409CA270
{
    ID3D11DeviceContext_1409CA270* pContext = nullptr;   // 0x20
    void* pAnnotation = nullptr;        // 0x28
    Unknown_1409CA270* p30 = nullptr;
    int nType;                          // 0x38
    Device_1409CA270* pDevice;                // 0x40
    void* p48 = nullptr;
    long nId = ++*(std::atomic<int>*)&g_0000000141C1DD88;   // 0x50
    Query_1409CA270* pQuery = nullptr;        // 0x58
    Range_1409CA270 t60;
    Array_1409CA270 t70;
    Pair_1409CA270 t88;
    void* p98;
    Array_1409CA270 tA0;
    Array_1409CA270 tB8;

    ComputeQueue_1409CA270(DeviceBase_1409CA270* pOwnerBase, Device_1409CA270* pOwner) : CmdQueueBase_1409CA270(pOwnerBase, g_000000014167C278), pDevice(pOwner)
    {
        pVtbl = g_000000014167C660;
    }

    Error_1409D5910 Init(const QueueDesc_1409CA270* pDesc);
    Error_1409D5910 Start(const QueueDesc_1409CA270* pDesc);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the queue logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// pm_dx11::CmdQueueImpl<CopyCmdQueueTraits>
struct CopyQueue_1409CA270 : CmdQueueBase_1409CA270
{
    ID3D11DeviceContext_1409CA270* pContext = nullptr;   // 0x20
    void* pAnnotation = nullptr;        // 0x28
    Unknown_1409CA270* p30 = nullptr;
    int nType;                          // 0x38
    Device_1409CA270* pDevice;                // 0x40
    void* p48 = nullptr;
    long nId = ++*(std::atomic<int>*)&g_0000000141C1DD88;   // 0x50
    Query_1409CA270* pQuery = nullptr;        // 0x58
    Range_1409CA270 t60;
    Array_1409CA270 t70;
    Pair_1409CA270 t88;
    void* p98;
    Array_1409CA270 tA0;
    Array_1409CA270 tB8;

    CopyQueue_1409CA270(DeviceBase_1409CA270* pOwnerBase, Device_1409CA270* pOwner) : CmdQueueBase_1409CA270(pOwnerBase, g_000000014167C6A8), pDevice(pOwner)
    {
        pVtbl = g_000000014167CB80;
    }

    Error_1409D5910 Init(const QueueDesc_1409CA270* pDesc);
    Error_1409D5910 Start(const QueueDesc_1409CA270* pDesc);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the queue logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};


struct Device_1409CA270
{
    void* pVtbl;
    DeviceBase_1409CA270* pBase;              // 0x008
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x40];
    ID3D11Device_1409CA270* pDevice;          // 0x058
    char unk060[0x20];
    ID3D11DeviceContext_1409CA270* pContext;  // 0x080
    void* pAnnotation;                  // 0x088
    char unk090[8];
    void* p98;                          // 0x098
    char unk0A0[0x1E0];
    Unknown_1409CA270* p280;                  // 0x280
    char unk288[8];
    GraphicsQueue_1409CA270* pGraphicsQueues; // 0x290
    ComputeQueue_1409CA270* pComputeQueues;   // 0x298
    CopyQueue_1409CA270* pCopyQueues;         // 0x2A0
    unsigned int nGraphicsQueues;       // 0x2A8
    unsigned int nComputeQueues;        // 0x2AC
    unsigned int nCopyQueues;           // 0x2B0
    char unk2B4[0x4D8 - 0x2B4];
    bool bDeferred;                     // 0x4D8

    long GetReason(long hResult);
    Error_1409D5910 CreateQueues(unsigned int nQueues, const QueueDesc_1409CA270* pDescs);
};

// A lost device has the real reason
inline long Device_1409CA270::GetReason(long hResult)
{
    if (hResult == (long)0x887A0005)
        hResult = pDevice->GetDeviceRemovedReason();
    return hResult;
}

inline Error_1409D5910 ComputeQueue_1409CA270::Init(const QueueDesc_1409CA270* pDesc)
{
    nType = pDesc->nType;
    p48 = pDevice->p98;
    ID3D11Device_1409CA270* const pD3DDevice = pDevice->pDevice;
    CD3D11_QUERY_DESC_1409CA270 tDesc(0);
    const long hCreate = pD3DDevice->CreateQuery(&tDesc, &pQuery);
    if (hCreate < 0)
    {
        return sub_00000001409A2A10(2, "pm_dx11::CmdQueueImpl<struct pm_dx11::ComputeCmdQueueTraits>::Init", MakeError_1409D5910(pDevice->GetReason(hCreate)), "CreateQuery Failed");
    }
    if (!pDevice->bDeferred)
        pDevice->pContext->End(pQuery);
    return Error_1409D5910(0);
}

inline Error_1409D5910 ComputeQueue_1409CA270::Start(const QueueDesc_1409CA270* pDesc)
{
    Error_1409D5910 tError = Init(pDesc);
    if (tError.nCode)
        return tError;
    Unknown_1409CA270* pNew = pDevice->p280;
    if (pNew)
        pNew->AddRef();
    p30 = pNew;
    pAnnotation = pDevice->pAnnotation;
    return Error_1409D5910(0);
}

inline Error_1409D5910 CopyQueue_1409CA270::Init(const QueueDesc_1409CA270* pDesc)
{
    nType = pDesc->nType;
    p48 = pDevice->p98;
    ID3D11Device_1409CA270* const pD3DDevice = pDevice->pDevice;
    CD3D11_QUERY_DESC_1409CA270 tDesc(0);
    const long hCreate = pD3DDevice->CreateQuery(&tDesc, &pQuery);
    if (hCreate < 0)
    {
        return sub_00000001409A2A10(2, "pm_dx11::CmdQueueImpl<struct pm_dx11::CopyCmdQueueTraits>::Init", MakeError_1409D5910(pDevice->GetReason(hCreate)), "CreateQuery Failed");
    }
    if (!pDevice->bDeferred)
        pDevice->pContext->End(pQuery);
    return Error_1409D5910(0);
}

inline Error_1409D5910 CopyQueue_1409CA270::Start(const QueueDesc_1409CA270* pDesc)
{
    Error_1409D5910 tError = Init(pDesc);
    if (tError.nCode)
        return tError;
    Unknown_1409CA270* pNew = pDevice->p280;
    if (pNew)
        pNew->AddRef();
    p30 = pNew;
    return Error_1409D5910(0);
}

// 0x00000001409CA270
Error_1409D5910 Device_1409CA270::CreateQueues(unsigned int nQueues, const QueueDesc_1409CA270* pDescs)
{
    nGraphicsQueues = 0;
    nComputeQueues = 0;
    nCopyQueues = 0;
    const QueueDesc_1409CA270* apGraphics[8];
    const QueueDesc_1409CA270* apCompute[8];
    const QueueDesc_1409CA270* apCopy[8];
    for (unsigned int i = 0; i < nQueues; ++i)
    {
        const QueueDesc_1409CA270* pDesc = &pDescs[i];
        apGraphics[nGraphicsQueues] = pDesc;
        nGraphicsQueues += pDesc->nType == 0;
        apCompute[nComputeQueues] = pDesc;
        nComputeQueues += pDesc->nType == 1;
        apCopy[nCopyQueues] = pDesc;
        nCopyQueues += pDesc->nType == 2;
    }
    pGraphicsQueues = (GraphicsQueue_1409CA270*)pAllocator->Allocate(nGraphicsQueues * sizeof(GraphicsQueue_1409CA270) + nComputeQueues * sizeof(ComputeQueue_1409CA270) + nCopyQueues * sizeof(CopyQueue_1409CA270), 16);
    for (unsigned int i = 0; i < nGraphicsQueues; ++i)
    {
        GraphicsQueue_1409CA270* pQueue = new (&pGraphicsQueues[i]) GraphicsQueue_1409CA270(pBase, this);
        Error_1409D5910 tError = pQueue->Start(apGraphics[i]);
        if (tError.nCode)
            return tError;
    }
    pComputeQueues = (ComputeQueue_1409CA270*)(pGraphicsQueues + nGraphicsQueues);
    for (unsigned int i = 0; i < nComputeQueues; ++i)
    {
        ComputeQueue_1409CA270* pQueue = new (&pComputeQueues[i]) ComputeQueue_1409CA270(pBase, this);
        Error_1409D5910 tError = pQueue->Start(apCompute[i]);
        if (tError.nCode)
            return tError;
    }
    pCopyQueues = (CopyQueue_1409CA270*)(pComputeQueues + nComputeQueues);
    for (unsigned int i = 0; i < nCopyQueues; ++i)
    {
        CopyQueue_1409CA270* pQueue = new (&pCopyQueues[i]) CopyQueue_1409CA270(pBase, this);
        Error_1409D5910 tError = pQueue->Start(apCopy[i]);
        if (tError.nCode)
            return tError;
    }
    return Error_1409D5910(0);
}
