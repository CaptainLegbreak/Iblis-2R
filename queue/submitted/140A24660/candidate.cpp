#include <intrin.h>
#include <new>

struct Allocator_140A24660
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_0000000140A2D530
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A2D530() {}
    ErrorInfo_0000000140A2D530(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_140A24660
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct ComPtr_140A24660
{
    IUnknown_140A24660* p;                      // 0x00

    ComPtr_140A24660() : p(nullptr) {}
    ~ComPtr_140A24660()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct Range_140A24510;
struct Group_140A24510;
struct Layout_140A24510;
void sub_0000000140A24510(Range_140A24510* pRanges, unsigned int nGroups, Group_140A24510* pGroups, unsigned long long nLayouts, Layout_140A24510** ppLayouts);   // 0x0000000140A24510

struct ComputePipeline_140A24660
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    ComPtr_140A24660 pState;                    // 0x08
    Range_140A24510* pRanges;                   // 0x10
    unsigned int nRanges = 0;                   // 0x18

    ComputePipeline_140A24660() = default;
};
struct RootSignature_140A24660
{
    int nId;                                    // 0x00
    void* pSignature;                           // 0x08
    Group_140A24510* pGroups;                   // 0x10
    unsigned int nGroups;                       // 0x18
};
struct Bytecode_140A24660
{
    const void* pCode;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct Shader_140A24660
{
    char pad00[0x28];
    Bytecode_140A24660 tCode;                   // 0x28
};
struct ComputePipelineDesc_140A24660
{
    RootSignature_140A24660* pRootSignature;    // 0x00
    Shader_140A24660* pShader;                  // 0x08
};
inline void GetRanges_140A24660(Range_140A24510* pRanges, const RootSignature_140A24660* pRoot, Shader_140A24660* pShader)
{
    sub_0000000140A24510(pRanges, pRoot->nGroups, pRoot->pGroups, 1, (Layout_140A24510**)&pShader);
}
struct CachedState_140A24660
{
    const void* pBlob;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct ComputeStateDesc_140A24660
{
    void* pRootSignature;                       // 0x00
    Bytecode_140A24660 tCode;                   // 0x08
    unsigned int nNodeMask;                     // 0x18
    CachedState_140A24660 tCached;              // 0x20
    int nFlags;                                 // 0x30
};
extern const char g_0000000141766DB0[];   // 0x0000000141766DB0

struct ID3D12Device_140A24660;
struct ID3D12DeviceVtbl_140A24660
{
    void* aSlots[11];
    int (*CreateComputePipelineState)(ID3D12Device_140A24660* pThis, const ComputeStateDesc_140A24660* pDesc, const void* pId, void** ppState);   // 0x58
};
struct ID3D12Device_140A24660
{
    const ID3D12DeviceVtbl_140A24660* pVtbl;
};

struct Device_0000000140A2D530
{
    char pad00[0x10];
    Allocator_140A24660* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A24660* pDevice;            // 0x68

    ErrorInfo_0000000140A2D530 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A2D530 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2D530 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A2D530 CreateComputePipeline(const ComputePipelineDesc_140A24660* pDesc, ComputePipeline_140A24660** ppPipeline);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A24660
{
    F tFunc;
    bool bActive;

    Guard_140A24660(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A24660()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateComputePipeline: makes a pipeline with the slot range of each root parameter behind it.
// 0x0000000140A24660
ErrorInfo_0000000140A2D530 Device_0000000140A2D530::CreateComputePipeline(const ComputePipelineDesc_140A24660* pDesc, ComputePipeline_140A24660** ppPipeline)
{
    RootSignature_140A24660* pRoot = pDesc->pRootSignature;
    const unsigned long long nSize = sizeof(ComputePipeline_140A24660) + pRoot->nGroups * 8ull;
    ComputePipeline_140A24660* pNew = new (pAllocator->Allocate(nSize, 16)) ComputePipeline_140A24660();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~ComputePipeline_140A24660();
            pAllocator->Free(pNew);
        }
    };
    Guard_140A24660<decltype(tClean)> tGuard(tClean);
    pNew->pRanges = (Range_140A24510*)(pNew + 1);
    pNew->nRanges = pRoot->nGroups;
    GetRanges_140A24660((Range_140A24510*)(pNew + 1), pRoot, pDesc->pShader);
    ComputeStateDesc_140A24660 tState = {};
    tState.pRootSignature = pRoot->pSignature;
    tState.tCode = pDesc->pShader->tCode;
    tState.nNodeMask = 0;
    tState.tCached.pBlob = nullptr;
    tState.tCached.nSize = 0;
    tState.nFlags = 0;
    int hResult = pDevice->pVtbl->CreateComputePipelineState(pDevice, &tState, g_0000000141766DB0, (void**)&pNew->pState.p);
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateComputePipeline", sub_0000000140A222E0(hResult), "CreateComputePipelineState Failed");
    *ppPipeline = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A2D530(0, 0, 0);
}
