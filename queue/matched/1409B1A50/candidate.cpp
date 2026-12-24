#include <intrin.h>
#include <new>

struct Allocator_1409B1A50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BA920() {}
    ErrorInfo_00000001409BA920(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_1409B1A50
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct ComPtr_1409B1A50
{
    IUnknown_1409B1A50* p;                      // 0x00

    ComPtr_1409B1A50() : p(nullptr) {}
    ~ComPtr_1409B1A50()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct Range_1409B1900;
struct Group_1409B1900;
struct Layout_1409B1900;
void sub_00000001409B1900(Range_1409B1900* pRanges, unsigned int nGroups, Group_1409B1900* pGroups, unsigned long long nLayouts, Layout_1409B1900** ppLayouts);   // 0x00000001409B1900

struct ComputePipeline_1409B1A50
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ComPtr_1409B1A50 pState;                    // 0x08
    Range_1409B1900* pRanges;                   // 0x10
    unsigned int nRanges = 0;                   // 0x18

    ComputePipeline_1409B1A50() = default;
};
struct RootSignature_1409B1A50
{
    int nId;                                    // 0x00
    void* pSignature;                           // 0x08
    Group_1409B1900* pGroups;                   // 0x10
    unsigned int nGroups;                       // 0x18
};
struct Bytecode_1409B1A50
{
    const void* pCode;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct Shader_1409B1A50
{
    char pad00[0x28];
    Bytecode_1409B1A50 tCode;                   // 0x28
};
struct ComputePipelineDesc_1409B1A50
{
    RootSignature_1409B1A50* pRootSignature;    // 0x00
    Shader_1409B1A50* pShader;                  // 0x08
};
inline void GetRanges_1409B1A50(Range_1409B1900* pRanges, const RootSignature_1409B1A50* pRoot, Shader_1409B1A50* pShader)
{
    sub_00000001409B1900(pRanges, pRoot->nGroups, pRoot->pGroups, 1, (Layout_1409B1900**)&pShader);
}
struct CachedState_1409B1A50
{
    const void* pBlob;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
struct ComputeStateDesc_1409B1A50
{
    void* pRootSignature;                       // 0x00
    Bytecode_1409B1A50 tCode;                   // 0x08
    unsigned int nNodeMask;                     // 0x18
    CachedState_1409B1A50 tCached;              // 0x20
    int nFlags;                                 // 0x30
};
extern const char g_00000001416799C8[];   // 0x00000001416799C8

struct ID3D12Device_1409B1A50;
struct ID3D12DeviceVtbl_1409B1A50
{
    void* aSlots[11];
    int (*CreateComputePipelineState)(ID3D12Device_1409B1A50* pThis, const ComputeStateDesc_1409B1A50* pDesc, const void* pId, void** ppState);   // 0x58
};
struct ID3D12Device_1409B1A50
{
    const ID3D12DeviceVtbl_1409B1A50* pVtbl;
};

struct Device_00000001409BA920
{
    char pad00[0x10];
    Allocator_1409B1A50* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B1A50* pDevice;            // 0x68

    ErrorInfo_00000001409BA920 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    ErrorInfo_00000001409BA920 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BA920 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BA920 CreateComputePipeline(const ComputePipelineDesc_1409B1A50* pDesc, ComputePipeline_1409B1A50** ppPipeline);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B1A50
{
    F tFunc;
    bool bActive;

    Guard_1409B1A50(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B1A50()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateComputePipeline: makes a pipeline with the slot range of each root parameter behind it.
// 0x00000001409B1A50
ErrorInfo_00000001409BA920 Device_00000001409BA920::CreateComputePipeline(const ComputePipelineDesc_1409B1A50* pDesc, ComputePipeline_1409B1A50** ppPipeline)
{
    RootSignature_1409B1A50* pRoot = pDesc->pRootSignature;
    const unsigned long long nSize = sizeof(ComputePipeline_1409B1A50) + pRoot->nGroups * 8ull;
    ComputePipeline_1409B1A50* pNew = new (pAllocator->Allocate(nSize, 16)) ComputePipeline_1409B1A50();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~ComputePipeline_1409B1A50();
            pAllocator->Free(pNew);
        }
    };
    Guard_1409B1A50<decltype(tClean)> tGuard(tClean);
    pNew->pRanges = (Range_1409B1900*)(pNew + 1);
    pNew->nRanges = pRoot->nGroups;
    GetRanges_1409B1A50((Range_1409B1900*)(pNew + 1), pRoot, pDesc->pShader);
    ComputeStateDesc_1409B1A50 tState = {};
    tState.pRootSignature = pRoot->pSignature;
    tState.tCode = pDesc->pShader->tCode;
    tState.nNodeMask = 0;
    tState.tCached.pBlob = nullptr;
    tState.tCached.nSize = 0;
    tState.nFlags = 0;
    int hResult = pDevice->pVtbl->CreateComputePipelineState(pDevice, &tState, g_00000001416799C8, (void**)&pNew->pState.p);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateComputePipeline", sub_00000001409AF6D0(hResult), "CreateComputePipelineState Failed");
    *ppPipeline = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BA920(0, 0, 0);
}
