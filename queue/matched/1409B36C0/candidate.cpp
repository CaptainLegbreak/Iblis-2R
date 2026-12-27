#include <d3d12.h>
#include <intrin.h>
#include <malloc.h>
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
extern const D3D12_PRIMITIVE_TOPOLOGY_TYPE g_000000014158E8F0[];   // 0x000000014158E8F0
extern const D3D12_PRIMITIVE_TOPOLOGY g_000000014158EA00[];   // 0x000000014158EA00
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
struct Layout_1409B36C0
{
    IAllocator_415AEB00* pAllocator;
    unsigned long long nSize;
    char* pMemory;

    explicit Layout_1409B36C0(IAllocator_415AEB00* p) : pAllocator(p), nSize(0), pMemory(nullptr) {}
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

struct RootSignature_1409B36C0
{
    int nId;                                // 0x00
    ID3D12RootSignature* pRootSignature;    // 0x08
    Group_1409B1900* pSlots;                // 0x10
    unsigned int nSlots;                    // 0x18
};
struct Shader_1409B36C0
{
    char unk00[0x28];
    D3D12_SHADER_BYTECODE tBytecode;        // 0x28
};
struct VertexAttribute_1409B36C0
{
    unsigned int nIndex;                    // 0x00
    unsigned char nFormat;                  // 0x04
    unsigned int nOffset;                   // 0x08
    const char* szSemantic;                 // 0x10
    unsigned int nSemanticIndex;            // 0x18
};
struct VertexBufferDesc_1409B36C0
{
    unsigned int nStride;                   // 0x00
    unsigned char bPerInstance;             // 0x04
    unsigned int nAttributes;               // 0x08
    const VertexAttribute_1409B36C0* pAttributes; // 0x10
};
struct VertexBufferFormat_1409B36C0
{
    int nId;                                // 0x00
    const VertexBufferDesc_1409B36C0* pDesc;      // 0x08
};
struct BlendAttachment_1409B36C0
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
struct StencilFace_1409B36C0
{
    unsigned char nFunc;                    // 0x00
    unsigned char nFail;                    // 0x01
    unsigned char nDepthFail;               // 0x02
    unsigned char nPass;                    // 0x03
};
struct StreamOutEntry_1409B36C0
{
    unsigned int nStream;                   // 0x00
    const char* szSemantic;                 // 0x08
    unsigned int nSemanticIndex;            // 0x10
    unsigned char nStartComponent;          // 0x14
    unsigned char nComponents;              // 0x15
    unsigned char nSlot;                    // 0x16
};
struct RenderPipelineDesc_1409B36C0
{
    const RootSignature_1409B36C0* pRootSignature;   // 0x00
    bool bAlphaToCoverage;                  // 0x08
    bool bIndependentBlend;                 // 0x09
    BlendAttachment_1409B36C0 aBlend[8];          // 0x0A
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
    char unk63;
    bool bStencilTest;                      // 0x64
    unsigned char nStencilReadMask;         // 0x65
    unsigned char nStencilWriteMask;        // 0x66
    StencilFace_1409B36C0 tFront;                 // 0x67
    StencilFace_1409B36C0 tBack;                  // 0x6B
    unsigned int nRenderTargets;            // 0x70
    unsigned char anRenderTargetFormats[8]; // 0x74
    unsigned char nDepthFormat;             // 0x7C
    unsigned char nSampleShift;             // 0x7D
    const char* szName;                     // 0x80
    const Shader_1409B36C0* pVertexShader;        // 0x88
    const Shader_1409B36C0* pPixelShader;         // 0x90
    const Shader_1409B36C0* pDomainShader;        // 0x98
    const Shader_1409B36C0* pHullShader;          // 0xA0
    const Shader_1409B36C0* pGeometryShader;      // 0xA8
    unsigned int nVertexBuffers;            // 0xB0
    const VertexBufferFormat_1409B36C0* const* ppVertexBuffers;   // 0xB8
    unsigned char nTopology;                // 0xC0
    unsigned int nPatchPoints;              // 0xC4
    unsigned int nStreamOutEntries;         // 0xC8
    const StreamOutEntry_1409B36C0* pStreamOutEntries;   // 0xD0
    unsigned int nStreamOutStrides;         // 0xD8
    const unsigned int* pStreamOutStrides;  // 0xE0
    unsigned int nRasterizedStream;         // 0xE8
};
struct RenderPipeline_1409B36C0
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ID3D12PipelineState* pState = nullptr;  // 0x08
    D3D12_PRIMITIVE_TOPOLOGY nTopology;     // 0x10
    Range_1409B1900* pRanges = nullptr;     // 0x18
    unsigned int nRanges = 0;               // 0x20
};

inline D3D12_SHADER_BYTECODE GetBytecode_1409B36C0(const Shader_1409B36C0* pShader)
{
    if (pShader)
        return pShader->tBytecode;
    return {};
}

struct Device_1409B36C0
{
    char unk00[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x10

    Error_1409D5910 sub_00000001409EB140(const RenderPipelineDesc_1409B36C0* pDesc, const D3D12_GRAPHICS_PIPELINE_STATE_DESC* pStateDesc, RenderPipeline_1409B36C0* pPipeline);   // 0x00000001409EB140
    Error_1409D5910 CreateRenderPipeline(const RenderPipelineDesc_1409B36C0* pDesc, RenderPipeline_1409B36C0** ppPipeline);
};

// pm_dx12::Device::CreateRenderPipeline: turns the description into Direct3D 12's and has the state object made.
// 0x00000001409B36C0
Error_1409D5910 Device_1409B36C0::CreateRenderPipeline(const RenderPipelineDesc_1409B36C0* pDesc, RenderPipeline_1409B36C0** ppPipeline)
{
    const RootSignature_1409B36C0* pRootSignature = pDesc->pRootSignature;
    Layout_1409B36C0 tLayout(pAllocator);
    const unsigned long long nPipelineAt = tLayout.Add<RenderPipeline_1409B36C0>(1);
    const unsigned long long nRangesAt = tLayout.Add<Range_1409B1900>(pRootSignature->nSlots);
    tLayout.Allocate();
    RenderPipeline_1409B36C0* pPipeline = new (tLayout.pMemory + nPipelineAt) RenderPipeline_1409B36C0();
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
        const Shader_1409B36C0* apShaders[5] = { pDesc->pVertexShader, pDesc->pPixelShader, pDesc->pDomainShader, pDesc->pHullShader, pDesc->pGeometryShader };
        sub_00000001409B1900(pPipeline->pRanges, pRootSignature->nSlots, pRootSignature->pSlots, 5, (Layout_1409B1900**)apShaders);
    }

    D3D12_GRAPHICS_PIPELINE_STATE_DESC tState;
    tState.pRootSignature = pRootSignature->pRootSignature;
    tState.VS = GetBytecode_1409B36C0(pDesc->pVertexShader);
    tState.PS = GetBytecode_1409B36C0(pDesc->pPixelShader);
    tState.DS = GetBytecode_1409B36C0(pDesc->pDomainShader);
    tState.HS = GetBytecode_1409B36C0(pDesc->pHullShader);
    tState.GS = GetBytecode_1409B36C0(pDesc->pGeometryShader);

    D3D12_SO_DECLARATION_ENTRY* pEntries = (D3D12_SO_DECLARATION_ENTRY*)_alloca(pDesc->nStreamOutEntries * sizeof(D3D12_SO_DECLARATION_ENTRY));
    for (unsigned int i = 0; i < pDesc->nStreamOutEntries; ++i)
    {
        const StreamOutEntry_1409B36C0* pEntry = &pDesc->pStreamOutEntries[i];
        pEntries[i].Stream = pEntry->nStream;
        pEntries[i].SemanticName = pEntry->szSemantic;
        pEntries[i].SemanticIndex = pEntry->nSemanticIndex;
        pEntries[i].StartComponent = pEntry->nStartComponent;
        pEntries[i].ComponentCount = pEntry->nComponents;
        pEntries[i].OutputSlot = pEntry->nSlot;
    }
    tState.StreamOutput.pSODeclaration = pEntries;
    tState.StreamOutput.NumEntries = pDesc->nStreamOutEntries;
    tState.StreamOutput.pBufferStrides = pDesc->pStreamOutStrides;
    tState.StreamOutput.NumStrides = pDesc->nStreamOutStrides;
    tState.StreamOutput.RasterizedStream = pDesc->nRasterizedStream;

    tState.BlendState.AlphaToCoverageEnable = pDesc->bAlphaToCoverage;
    tState.BlendState.IndependentBlendEnable = pDesc->bIndependentBlend;
    for (unsigned int i = 0; i < pDesc->nRenderTargets; ++i)
    {
        const BlendAttachment_1409B36C0* pBlend = &pDesc->aBlend[i];
        tState.BlendState.RenderTarget[i].BlendEnable = pBlend->bEnable;
        tState.BlendState.RenderTarget[i].LogicOpEnable = FALSE;
        tState.BlendState.RenderTarget[i].SrcBlend = g_000000014158EA90[pBlend->nColorSource];
        tState.BlendState.RenderTarget[i].DestBlend = g_000000014158EA90[pBlend->nColorDest];
        tState.BlendState.RenderTarget[i].BlendOp = g_000000014158EA28[pBlend->nColorOp];
        tState.BlendState.RenderTarget[i].SrcBlendAlpha = g_000000014158EA90[pBlend->nAlphaSource];
        tState.BlendState.RenderTarget[i].DestBlendAlpha = g_000000014158EA90[pBlend->nAlphaDest];
        tState.BlendState.RenderTarget[i].BlendOpAlpha = g_000000014158EA28[pBlend->nAlphaOp];
        tState.BlendState.RenderTarget[i].LogicOp = D3D12_LOGIC_OP_NOOP;
        tState.BlendState.RenderTarget[i].RenderTargetWriteMask = pBlend->nWriteMask;
    }
    for (unsigned int i = pDesc->nRenderTargets; i < 8; ++i)
    {
        const D3D12_RENDER_TARGET_BLEND_DESC tDefault = { FALSE, FALSE, D3D12_BLEND_ONE, D3D12_BLEND_ZERO, D3D12_BLEND_OP_ADD,
            D3D12_BLEND_ONE, D3D12_BLEND_ZERO, D3D12_BLEND_OP_ADD, D3D12_LOGIC_OP_NOOP, D3D12_COLOR_WRITE_ENABLE_ALL };
        tState.BlendState.RenderTarget[i] = tDefault;
    }
    tState.SampleMask = 0xFFFFFFFF;

    tState.RasterizerState.FillMode = pDesc->bWireframe ? D3D12_FILL_MODE_WIREFRAME : D3D12_FILL_MODE_SOLID;
    tState.RasterizerState.CullMode = g_000000014158E908[pDesc->nCullMode];
    tState.RasterizerState.FrontCounterClockwise = pDesc->bFrontCounterClockwise;
    tState.RasterizerState.DepthBias = pDesc->nDepthBias;
    tState.RasterizerState.DepthBiasClamp = pDesc->fDepthBiasClamp;
    tState.RasterizerState.SlopeScaledDepthBias = pDesc->fSlopeScaledDepthBias;
    tState.RasterizerState.DepthClipEnable = !pDesc->bDepthClamp;
    tState.RasterizerState.MultisampleEnable = FALSE;
    tState.RasterizerState.AntialiasedLineEnable = FALSE;
    tState.RasterizerState.ForcedSampleCount = 0;
    tState.RasterizerState.ConservativeRaster = D3D12_CONSERVATIVE_RASTERIZATION_MODE_OFF;

    tState.DepthStencilState.DepthEnable = pDesc->bDepthTest;
    tState.DepthStencilState.DepthWriteMask = pDesc->bDepthWrite ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO;
    tState.DepthStencilState.DepthFunc = g_000000014158E918[pDesc->nDepthFunc];
    tState.DepthStencilState.StencilEnable = pDesc->bStencilTest;
    tState.DepthStencilState.StencilReadMask = pDesc->nStencilReadMask;
    tState.DepthStencilState.StencilWriteMask = pDesc->nStencilWriteMask;
    tState.DepthStencilState.FrontFace.StencilFailOp = g_000000014158E9E0[pDesc->tFront.nFail];
    tState.DepthStencilState.FrontFace.StencilDepthFailOp = g_000000014158E9E0[pDesc->tFront.nDepthFail];
    tState.DepthStencilState.FrontFace.StencilPassOp = g_000000014158E9E0[pDesc->tFront.nPass];
    tState.DepthStencilState.FrontFace.StencilFunc = g_000000014158E918[pDesc->tFront.nFunc];
    tState.DepthStencilState.BackFace.StencilFailOp = g_000000014158E9E0[pDesc->tBack.nFail];
    tState.DepthStencilState.BackFace.StencilDepthFailOp = g_000000014158E9E0[pDesc->tBack.nDepthFail];
    tState.DepthStencilState.BackFace.StencilPassOp = g_000000014158E9E0[pDesc->tBack.nPass];
    tState.DepthStencilState.BackFace.StencilFunc = g_000000014158E918[pDesc->tBack.nFunc];

    unsigned int nElements = 0;
    D3D12_INPUT_ELEMENT_DESC aElements[D3D12_IA_VERTEX_INPUT_STRUCTURE_ELEMENT_COUNT];
    for (unsigned int i = 0; i < pDesc->nVertexBuffers; ++i)
    {
        const VertexBufferFormat_1409B36C0* pFormat = pDesc->ppVertexBuffers[i];
        const VertexBufferDesc_1409B36C0* pBuffer = pFormat->pDesc;
        for (unsigned int j = 0; j < pBuffer->nAttributes; ++j)
        {
            const VertexAttribute_1409B36C0* pAttribute = &pBuffer->pAttributes[j];
            D3D12_INPUT_ELEMENT_DESC* pElement = &aElements[nElements++];
            if (pAttribute->szSemantic)
            {
                pElement->SemanticName = pAttribute->szSemantic;
                pElement->SemanticIndex = pAttribute->nSemanticIndex;
            }
            else
            {
                pElement->SemanticName = "Attr";
                pElement->SemanticIndex = pAttribute->nIndex;
            }
            pElement->Format = (DXGI_FORMAT)g_000000014158EB30[pAttribute->nFormat];
            pElement->InputSlot = i;
            pElement->AlignedByteOffset = pAttribute->nOffset;
            if (pBuffer->bPerInstance == 0)
            {
                pElement->InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA;
                pElement->InstanceDataStepRate = 0;
            }
            else
            {
                pElement->InputSlotClass = D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA;
                pElement->InstanceDataStepRate = 1;
            }
        }
    }
    tState.InputLayout.NumElements = nElements;
    tState.InputLayout.pInputElementDescs = nElements ? aElements : nullptr;
    tState.IBStripCutValue = D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED;
    if (pDesc->nTopology == 5)
    {
        tState.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_PATCH;
        pPipeline->nTopology = (D3D12_PRIMITIVE_TOPOLOGY)(D3D_PRIMITIVE_TOPOLOGY_1_CONTROL_POINT_PATCHLIST - 1 + pDesc->nPatchPoints);
    }
    else
    {
        tState.PrimitiveTopologyType = g_000000014158E8F0[pDesc->nTopology];
        pPipeline->nTopology = g_000000014158EA00[pDesc->nTopology];
    }
    tState.NumRenderTargets = pDesc->nRenderTargets;
    for (unsigned int i = 0; i < pDesc->nRenderTargets; ++i)
        tState.RTVFormats[i] = (DXGI_FORMAT)g_000000014158EB30[pDesc->anRenderTargetFormats[i]];
    for (unsigned int i = pDesc->nRenderTargets; i < 8; ++i)
        tState.RTVFormats[i] = DXGI_FORMAT_UNKNOWN;
    tState.DSVFormat = (DXGI_FORMAT)g_000000014158EB30[pDesc->nDepthFormat];
    tState.SampleDesc.Count = 1 << pDesc->nSampleShift;
    tState.SampleDesc.Quality = 0;
    tState.NodeMask = 0;
    tState.CachedPSO.pCachedBlob = nullptr;
    tState.CachedPSO.CachedBlobSizeInBytes = 0;
    tState.Flags = D3D12_PIPELINE_STATE_FLAG_NONE;

    const Error_1409D5910 tError = sub_00000001409EB140(pDesc, &tState, pPipeline);
    if (tError.nCode)
        return tError;
    *ppPipeline = pPipeline;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
