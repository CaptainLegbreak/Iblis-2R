// iblis: std:c++17
#include <d3d12.h>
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

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B17F0
{
    F tFunc;
    bool bActive;

    Guard_1409B17F0(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B17F0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88
extern const D3D12_CULL_MODE g_000000014158E908[];   // 0x000000014158E908
extern const D3D12_COMPARISON_FUNC g_000000014158E918[];   // 0x000000014158E918
extern const D3D12_STENCIL_OP g_000000014158E9E0[];   // 0x000000014158E9E0
extern const D3D12_BLEND_OP g_000000014158EA28[];   // 0x000000014158EA28
extern const D3D12_BLEND g_000000014158EA90[];   // 0x000000014158EA90
extern const unsigned int g_000000014158EB30[];   // 0x000000014158EB30

struct Group_1409B1900;
struct Layout_1409B1900;
struct Range_1409B1900
{
    unsigned int nStart;                    // 0x00
    unsigned int nCount;                    // 0x04
};
void sub_00000001409B1900(Range_1409B1900* pRanges, unsigned int nGroups, Group_1409B1900* pGroups, unsigned long long nLayouts, Layout_1409B1900** ppLayouts);   // 0x00000001409B1900

// Lays several objects out in one block of memory: first their places, then the memory, then the objects.
struct Layout_1409B3DF0
{
    IAllocator_415AEB00* pAllocator;
    unsigned long long nSize;
    char* pMemory;

    explicit Layout_1409B3DF0(IAllocator_415AEB00* p) : pAllocator(p), nSize(0), pMemory(nullptr) {}
    template <class T> unsigned long long Add(unsigned long long nCount)
    {
        const unsigned long long nAt = (nSize + alignof(T) - 1) & ~(unsigned long long)(alignof(T) - 1);
        nSize = nAt + nCount * sizeof(T);
        return nAt;
    }
    void Allocate() { pMemory = (char*)pAllocator->Allocate(nSize, 16); }
    template <class T> T* Get(unsigned long long nAt)
    {
        return (T*)(pMemory + nAt);
    }
};

struct RootSignature_1409B3DF0
{
    int nId;                                // 0x00
    ID3D12RootSignature* pRootSignature;    // 0x08
    Group_1409B1900* pSlots;                // 0x10
    unsigned int nSlots;                    // 0x18
};
struct Shader_1409B3DF0
{
    char unk00[0x28];
    D3D12_SHADER_BYTECODE tBytecode;        // 0x28
};
struct BlendAttachment_1409B3DF0
{
    bool bEnable;                           // 0x00
    unsigned char nColorSource;             // 0x01
    unsigned char nColorDest;               // 0x02
    unsigned char nColorOp;                 // 0x03
    unsigned char nAlphaSource;             // 0x04
    unsigned char nAlphaDest;               // 0x05
    unsigned char nAlphaOp;                 // 0x06
    unsigned char nWriteMask;               // 0x07
};
struct StencilFace_1409B3DF0
{
    unsigned char nFunc;                    // 0x00
    unsigned char nFail;                    // 0x01
    unsigned char nDepthFail;               // 0x02
    unsigned char nPass;                    // 0x03
};
// The description of a pipeline of mesh shaders
struct RenderPipelineDesc_1409B3DF0
{
    const RootSignature_1409B3DF0* pRootSignature;   // 0x00
    bool bAlphaToCoverage;                  // 0x08
    bool bIndependentBlend;                 // 0x09
    BlendAttachment_1409B3DF0 aBlend[8];          // 0x0A
    char unk4A[2];
    bool bWireframe;                        // 0x4C
    unsigned char nCullMode;                // 0x4D
    bool bFrontCounterClockwise;            // 0x4E
    int nDepthBias;                         // 0x50
    float fSlopeScaledDepthBias;            // 0x54
    float fDepthBiasClamp;                  // 0x58
    bool bDepthClamp;                       // 0x5C
    char unk5D[3];
    bool bDepthTest;                        // 0x60
    bool bDepthWrite;                       // 0x61
    unsigned char nDepthFunc;               // 0x62
    bool bDepthBounds;                      // 0x63
    bool bStencilTest;                      // 0x64
    unsigned char nStencilReadMask;         // 0x65
    unsigned char nStencilWriteMask;        // 0x66
    StencilFace_1409B3DF0 tFront;                 // 0x67
    StencilFace_1409B3DF0 tBack;                  // 0x6B
    unsigned int nRenderTargets;            // 0x70
    unsigned char anRenderTargetFormats[8]; // 0x74
    unsigned char nDepthFormat;             // 0x7C
    unsigned char nSampleShift;             // 0x7D
    const char* szName;                     // 0x80
    const Shader_1409B3DF0* pTaskShader;          // 0x88
    const Shader_1409B3DF0* pMeshShader;          // 0x90
    const Shader_1409B3DF0* pPixelShader;         // 0x98
};
struct RenderPipeline_1409B3DF0
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ID3D12PipelineState* pState = nullptr;  // 0x08
    D3D12_PRIMITIVE_TOPOLOGY nTopology;     // 0x10
    Range_1409B1900* pRanges = nullptr;     // 0x18
    unsigned int nRanges = 0;               // 0x20
};

inline D3D12_SHADER_BYTECODE GetBytecode_1409B3DF0(const Shader_1409B3DF0* pShader)
{
    if (pShader)
        return pShader->tBytecode;
    return {};
}

// One member of a pipeline state stream: what it is, then its value
template <D3D12_PIPELINE_STATE_SUBOBJECT_TYPE nTYPE, class T> struct alignas(void*) Subobject_1409B3DF0
{
    D3D12_PIPELINE_STATE_SUBOBJECT_TYPE nType;
    T tValue;

    Subobject_1409B3DF0() : nType(nTYPE) {}
    Subobject_1409B3DF0& operator=(const T& tNew)
    {
        tValue = tNew;
        return *this;
    }
    T* operator->() { return &tValue; }
};
struct StateStream_1409B3DF0
{
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_ROOT_SIGNATURE, ID3D12RootSignature*> tRootSignature;   // 0x000
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_AS, D3D12_SHADER_BYTECODE> tTaskShader;   // 0x010
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_MS, D3D12_SHADER_BYTECODE> tMeshShader;   // 0x028
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_PS, D3D12_SHADER_BYTECODE> tPixelShader;   // 0x040
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_BLEND, D3D12_BLEND_DESC> tBlend;   // 0x058
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SAMPLE_MASK, unsigned int> tSampleMask;   // 0x1A8
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RASTERIZER, D3D12_RASTERIZER_DESC> tRasterizer;   // 0x1B0
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL1, D3D12_DEPTH_STENCIL_DESC1> tDepthStencil;   // 0x1E0
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_RENDER_TARGET_FORMATS, D3D12_RT_FORMAT_ARRAY> tRenderTargets;   // 0x220
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_DEPTH_STENCIL_FORMAT, DXGI_FORMAT> tDepthFormat;   // 0x248
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_SAMPLE_DESC, DXGI_SAMPLE_DESC> tSample;   // 0x250
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_NODE_MASK, unsigned int> tNodeMask;   // 0x260
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_CACHED_PSO, D3D12_CACHED_PIPELINE_STATE> tCached;   // 0x268
    Subobject_1409B3DF0<D3D12_PIPELINE_STATE_SUBOBJECT_TYPE_FLAGS, D3D12_PIPELINE_STATE_FLAGS> tFlags;   // 0x280
};

struct Device_1409B3DF0
{
    char unk00[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x10
    char unk18[0x68 - 0x18];
    ID3D12Device* pDevice;                  // 0x68
    char unk70[0x10];
    ID3D12Device2* pDevice2;                // 0x80

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    Error_1409D5910 CreateMeshPipeline(const RenderPipelineDesc_1409B3DF0* pDesc, RenderPipeline_1409B3DF0** ppPipeline);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// Makes the state object of a pipeline of mesh shaders, from a stream of its parts. It logs as CreateRenderPipeline.
// 0x00000001409B3DF0
Error_1409D5910 Device_1409B3DF0::CreateMeshPipeline(const RenderPipelineDesc_1409B3DF0* pDesc, RenderPipeline_1409B3DF0** ppPipeline)
{
    const RootSignature_1409B3DF0* pRootSignature = pDesc->pRootSignature;
    Layout_1409B3DF0 tLayout(pAllocator);
    const unsigned long long nPipelineAt = tLayout.Add<RenderPipeline_1409B3DF0>(1);
    const unsigned long long nRangesAt = tLayout.Add<Range_1409B1900>(pRootSignature->nSlots);
    tLayout.Allocate();
    RenderPipeline_1409B3DF0* pPipeline = new (tLayout.pMemory + nPipelineAt) RenderPipeline_1409B3DF0();
    auto tClean = [&]
    {
        if (pPipeline)
        {
            if (pPipeline->pState)
            {
                pPipeline->pState->Release();
                pPipeline->pState = nullptr;
            }
            pAllocator->Free(pPipeline);
        }
    };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);

    pPipeline->pRanges = tLayout.Get<Range_1409B1900>(nRangesAt);
    pPipeline->nRanges = pRootSignature->nSlots;
    {
        const Shader_1409B3DF0* apShaders[3] = { pDesc->pTaskShader, pDesc->pMeshShader, pDesc->pPixelShader };
        sub_00000001409B1900(pPipeline->pRanges, pRootSignature->nSlots, pRootSignature->pSlots, 3, (Layout_1409B1900**)apShaders);
    }

    StateStream_1409B3DF0 tState;
    tState.tRootSignature = pRootSignature->pRootSignature;
    tState.tTaskShader = GetBytecode_1409B3DF0(pDesc->pTaskShader);
    tState.tMeshShader = GetBytecode_1409B3DF0(pDesc->pMeshShader);
    tState.tPixelShader = GetBytecode_1409B3DF0(pDesc->pPixelShader);

    tState.tBlend->AlphaToCoverageEnable = pDesc->bAlphaToCoverage;
    tState.tBlend->IndependentBlendEnable = pDesc->bIndependentBlend;
    for (unsigned int i = 0; i < pDesc->nRenderTargets; ++i)
    {
        const BlendAttachment_1409B3DF0* pBlend = &pDesc->aBlend[i];
        tState.tBlend->RenderTarget[i].BlendEnable = pBlend->bEnable;
        tState.tBlend->RenderTarget[i].LogicOpEnable = FALSE;
        tState.tBlend->RenderTarget[i].SrcBlend = g_000000014158EA90[pBlend->nColorSource];
        tState.tBlend->RenderTarget[i].DestBlend = g_000000014158EA90[pBlend->nColorDest];
        tState.tBlend->RenderTarget[i].BlendOp = g_000000014158EA28[pBlend->nColorOp];
        tState.tBlend->RenderTarget[i].SrcBlendAlpha = g_000000014158EA90[pBlend->nAlphaSource];
        tState.tBlend->RenderTarget[i].DestBlendAlpha = g_000000014158EA90[pBlend->nAlphaDest];
        tState.tBlend->RenderTarget[i].BlendOpAlpha = g_000000014158EA28[pBlend->nAlphaOp];
        tState.tBlend->RenderTarget[i].LogicOp = D3D12_LOGIC_OP_NOOP;
        tState.tBlend->RenderTarget[i].RenderTargetWriteMask = pBlend->nWriteMask;
    }
    for (unsigned int i = pDesc->nRenderTargets; i < 8; ++i)
    {
        const D3D12_RENDER_TARGET_BLEND_DESC tDefault = { FALSE, FALSE, D3D12_BLEND_ONE, D3D12_BLEND_ZERO, D3D12_BLEND_OP_ADD,
            D3D12_BLEND_ONE, D3D12_BLEND_ZERO, D3D12_BLEND_OP_ADD, D3D12_LOGIC_OP_NOOP, D3D12_COLOR_WRITE_ENABLE_ALL };
        tState.tBlend->RenderTarget[i] = tDefault;
    }
    tState.tSampleMask = 0xFFFFFFFF;

    tState.tRasterizer->FillMode = pDesc->bWireframe ? D3D12_FILL_MODE_WIREFRAME : D3D12_FILL_MODE_SOLID;
    tState.tRasterizer->CullMode = g_000000014158E908[pDesc->nCullMode];
    tState.tRasterizer->FrontCounterClockwise = pDesc->bFrontCounterClockwise;
    tState.tRasterizer->DepthBias = pDesc->nDepthBias;
    tState.tRasterizer->DepthBiasClamp = pDesc->fDepthBiasClamp;
    tState.tRasterizer->SlopeScaledDepthBias = pDesc->fSlopeScaledDepthBias;
    tState.tRasterizer->DepthClipEnable = !pDesc->bDepthClamp;
    tState.tRasterizer->MultisampleEnable = FALSE;
    tState.tRasterizer->AntialiasedLineEnable = FALSE;
    tState.tRasterizer->ForcedSampleCount = 0;
    tState.tRasterizer->ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

    tState.tDepthStencil->DepthEnable = pDesc->bDepthTest;
    tState.tDepthStencil->DepthWriteMask = pDesc->bDepthWrite ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO;
    tState.tDepthStencil->DepthFunc = g_000000014158E918[pDesc->nDepthFunc];
    tState.tDepthStencil->StencilEnable = pDesc->bStencilTest;
    tState.tDepthStencil->StencilReadMask = pDesc->nStencilReadMask;
    tState.tDepthStencil->StencilWriteMask = pDesc->nStencilWriteMask;
    tState.tDepthStencil->FrontFace.StencilFailOp = g_000000014158E9E0[pDesc->tFront.nFail];
    tState.tDepthStencil->FrontFace.StencilDepthFailOp = g_000000014158E9E0[pDesc->tFront.nDepthFail];
    tState.tDepthStencil->FrontFace.StencilPassOp = g_000000014158E9E0[pDesc->tFront.nPass];
    tState.tDepthStencil->FrontFace.StencilFunc = g_000000014158E918[pDesc->tFront.nFunc];
    tState.tDepthStencil->BackFace.StencilFailOp = g_000000014158E9E0[pDesc->tBack.nFail];
    tState.tDepthStencil->BackFace.StencilDepthFailOp = g_000000014158E9E0[pDesc->tBack.nDepthFail];
    tState.tDepthStencil->BackFace.StencilPassOp = g_000000014158E9E0[pDesc->tBack.nPass];
    tState.tDepthStencil->BackFace.StencilFunc = g_000000014158E918[pDesc->tBack.nFunc];

    tState.tDepthStencil->DepthBoundsTestEnable = pDesc->bDepthBounds;

    pPipeline->nTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    tState.tRenderTargets->NumRenderTargets = pDesc->nRenderTargets;
    for (unsigned int i = 0; i < pDesc->nRenderTargets; ++i)
        tState.tRenderTargets->RTFormats[i] = (DXGI_FORMAT)g_000000014158EB30[pDesc->anRenderTargetFormats[i]];
    for (unsigned int i = pDesc->nRenderTargets; i < 8; ++i)
        tState.tRenderTargets->RTFormats[i] = DXGI_FORMAT_UNKNOWN;
    tState.tDepthFormat = (DXGI_FORMAT)g_000000014158EB30[pDesc->nDepthFormat];
    tState.tSample->Count = 1 << pDesc->nSampleShift;
    tState.tSample->Quality = 0;
    tState.tNodeMask = 0;
    tState.tCached->pCachedBlob = nullptr;
    tState.tCached->CachedBlobSizeInBytes = 0;
    tState.tFlags = D3D12_PIPELINE_STATE_FLAG_NONE;

    const D3D12_PIPELINE_STATE_STREAM_DESC tStream = { sizeof(tState), &tState };
    const long hResult = pDevice2->CreatePipelineState(&tStream, __uuidof(ID3D12PipelineState), (void**)&pPipeline->pState);
    if (hResult < 0)
    {
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateRenderPipeline", MakeResult(hResult), "CreatePipelineState Failed");
    }
    *ppPipeline = pPipeline;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
