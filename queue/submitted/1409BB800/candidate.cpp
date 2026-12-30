#include <string.h>

// The start of a render pass in the DirectX 12 back end (pm_dx12).
void sub_00000001409C4B20(char* pContext);   // 0x00000001409C4B20
extern const int g_000000014158E9A0[];            // 0x000000014158E9A0
extern const int g_000000014158E9B0[];            // 0x000000014158E9B0
extern const unsigned int g_000000014158EB30[];   // 0x000000014158EB30

// Where a render target or depth view lives on the processor side.
struct CpuHandle_1409BB800
{
    unsigned long long ptr;
};

// What keeps track of whether a texture's memory is in use.
struct Resource_1409BC690
{
    char aUnknown00[8];
    void* pObject;                          // 0x08
};

// One subresource of a texture.
struct View_1409BB800
{
    char aUnknown00[8];
    CpuHandle_1409BB800 tHandle;            // 0x08
    char aUnknown10[8];
    void* pResource;                        // 0x18
    unsigned short nLastX;                  // 0x20
    unsigned short nLastY;                  // 0x22
    unsigned int nKind : 4;                 // 0x24
    unsigned int nFormat : 8;
    unsigned int nUnknown12 : 20;
    char aUnknown28[4];
    unsigned int nSubresource;              // 0x2C
    Resource_1409BC690* pResidency;        // 0x30

    unsigned char GetFormat() const { return (unsigned char)nFormat; }
    unsigned int GetWidth() const { return nLastX + 1; }
    unsigned int GetHeight() const { return nLastY + 1; }
};

// What happens to an attachment at the start and at the end of a pass.
enum LoadAction_1409BB800 : unsigned char
{
    LOAD_DISCARD = 0,
    LOAD_KEEP = 1,
    LOAD_CLEAR = 2
};
enum StoreAction_1409BB800 : unsigned char
{
    STORE_DISCARD = 0,
    STORE_KEEP = 1,
    STORE_RESOLVE = 2,
    STORE_KEEP_AND_RESOLVE = 3
};
struct ColorAction_1409BB800
{
    LoadAction_1409BB800 nLoad;             // 0x00
    StoreAction_1409BB800 nStore;           // 0x01
    View_1409BB800* pResolve;               // 0x08
    float aClear[4];                        // 0x10

    unsigned char KeepsOnly() const { return nStore != STORE_RESOLVE && nStore != STORE_KEEP_AND_RESOLVE; }
};
struct DepthAction_1409BB800
{
    LoadAction_1409BB800 nLoad;             // 0x00
    StoreAction_1409BB800 nStore;           // 0x01
    View_1409BB800* pResolve;               // 0x08
    float fClear;                           // 0x10

    unsigned char KeepsOnly() const { return nStore != STORE_RESOLVE && nStore != STORE_KEEP_AND_RESOLVE; }
};
struct StencilAction_1409BB800
{
    LoadAction_1409BB800 nLoad;             // 0x00
    StoreAction_1409BB800 nStore;           // 0x01
    View_1409BB800* pResolve;               // 0x08
    unsigned char nClear;                   // 0x10

    unsigned char KeepsOnly() const { return nStore != STORE_RESOLVE && nStore != STORE_KEEP_AND_RESOLVE; }
};
struct ColorAttachment_1409BB800
{
    View_1409BB800* pView;                  // 0x00
    unsigned char nState;                   // 0x08
    ColorAction_1409BB800 tAction;          // 0x10
};
struct DepthAttachment_1409BB800
{
    View_1409BB800* pView;                  // 0x00
    unsigned char nState;                   // 0x08
    DepthAction_1409BB800 tDepth;           // 0x10
    StencilAction_1409BB800 tStencil;       // 0x28
};

// A sample's place in the pixel, 0 to 15 with 8 in the middle.
struct SamplePosition_1409BB800
{
    unsigned char nX;                       // 0x00
    unsigned char nY;                       // 0x01
};
struct PassDesc_1409BB800
{
    unsigned int nColors;                   // 0x00
    const ColorAttachment_1409BB800* pColors;   // 0x08
    const DepthAttachment_1409BB800* pDepth;    // 0x10
    unsigned char nSampleBits;              // 0x18
    const SamplePosition_1409BB800* pSamplePositions;   // 0x20
};

// Direct3D 12's own structures.
struct D3D12_SAMPLE_POSITION
{
    signed char X;
    signed char Y;
};
struct D3D12_DEPTH_STENCIL_VALUE
{
    float Depth;
    unsigned char Stencil;
};
struct D3D12_CLEAR_VALUE
{
    unsigned int Format;                    // 0x00
    union
    {
        float Color[4];                     // 0x04
        D3D12_DEPTH_STENCIL_VALUE DepthStencil;
    };
};
struct D3D12_RENDER_PASS_BEGINNING_ACCESS
{
    int Type;                               // 0x00
    D3D12_CLEAR_VALUE ClearValue;           // 0x04
};
struct D3D12_RECT
{
    int left;
    int top;
    int right;
    int bottom;
};
struct D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS
{
    unsigned int SrcSubresource;            // 0x00
    unsigned int DstSubresource;            // 0x04
    unsigned int DstX;                      // 0x08
    unsigned int DstY;                      // 0x0C
    D3D12_RECT SrcRect;                     // 0x10
};
struct D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS
{
    void* pSrcResource;                     // 0x00
    void* pDstResource;                     // 0x08
    unsigned int SubresourceCount;          // 0x10
    const D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS* pSubresourceParameters;   // 0x18
    unsigned int Format;                    // 0x20
    int ResolveMode;                        // 0x24
    int PreserveResolveSource;              // 0x28
};
struct D3D12_RENDER_PASS_ENDING_ACCESS
{
    int Type;                               // 0x00
    D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS Resolve;   // 0x08
};
struct D3D12_RENDER_PASS_RENDER_TARGET_DESC
{
    CpuHandle_1409BB800 cpuDescriptor;                            // 0x00
    D3D12_RENDER_PASS_BEGINNING_ACCESS BeginningAccess;     // 0x08
    D3D12_RENDER_PASS_ENDING_ACCESS EndingAccess;           // 0x20
};
struct D3D12_RENDER_PASS_DEPTH_STENCIL_DESC
{
    CpuHandle_1409BB800 cpuDescriptor;                            // 0x00
    D3D12_RENDER_PASS_BEGINNING_ACCESS DepthBeginningAccess;   // 0x08
    D3D12_RENDER_PASS_BEGINNING_ACCESS StencilBeginningAccess; // 0x20
    D3D12_RENDER_PASS_ENDING_ACCESS DepthEndingAccess;      // 0x38
    D3D12_RENDER_PASS_ENDING_ACCESS StencilEndingAccess;    // 0x70
};
struct D3D12_DISCARD_REGION
{
    unsigned int NumRects;                  // 0x00
    const D3D12_RECT* pRects;               // 0x08
    unsigned int FirstSubresource;          // 0x10
    unsigned int NumSubresources;           // 0x14
};
struct ID3D12GraphicsCommandList4_1409BB800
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
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void OMSetRenderTargets(unsigned int nCount, const CpuHandle_1409BB800* pTargets, int bSingleRange, const CpuHandle_1409BB800* pDepth);
    virtual void ClearDepthStencilView(CpuHandle_1409BB800 tView, unsigned int nFlags, float fDepth, unsigned char nStencil, unsigned int nRects, const D3D12_RECT* pRects);
    virtual void ClearRenderTargetView(CpuHandle_1409BB800 tView, const float* pColor, unsigned int nRects, const D3D12_RECT* pRects);
    virtual void Slot49();
    virtual void Slot50();
    virtual void DiscardResource(void* pResource, const D3D12_DISCARD_REGION* pRegion);
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void SetSamplePositions(unsigned int nSamples, unsigned int nPixels, D3D12_SAMPLE_POSITION* pPositions);
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void BeginRenderPass(unsigned int nTargets, const D3D12_RENDER_PASS_RENDER_TARGET_DESC* pTargets, const D3D12_RENDER_PASS_DEPTH_STENCIL_DESC* pDepth, int nFlags);
};

inline D3D12_SAMPLE_POSITION ToD3D12(const SamplePosition_1409BB800& tPosition)
{
    D3D12_SAMPLE_POSITION tResult;
    tResult.X = tPosition.nX - 8;
    tResult.Y = tPosition.nY - 8;
    return tResult;
}

inline D3D12_CLEAR_VALUE MakeClearValue(unsigned char nFormat, const float (&aColor)[4])
{
    D3D12_CLEAR_VALUE tResult;
    tResult.Format = g_000000014158EB30[nFormat];
    memcpy(tResult.Color, aColor, sizeof(tResult.Color));
    return tResult;
}
inline D3D12_CLEAR_VALUE MakeClearValue(unsigned char nFormat, float fDepth)
{
    D3D12_CLEAR_VALUE tResult;
    tResult.Format = g_000000014158EB30[nFormat];
    tResult.DepthStencil.Depth = fDepth;
    tResult.DepthStencil.Stencil = 0;
    return tResult;
}
inline D3D12_CLEAR_VALUE MakeClearValue(unsigned char nFormat, unsigned char nStencil)
{
    D3D12_CLEAR_VALUE tResult;
    tResult.Format = g_000000014158EB30[nFormat];
    tResult.DepthStencil.Depth = 0.0f;
    tResult.DepthStencil.Stencil = nStencil;
    return tResult;
}

inline const float (&GetClear(const ColorAction_1409BB800& tAction))[4] { return tAction.aClear; }
inline float GetClear(const DepthAction_1409BB800& tAction) { return tAction.fClear; }
inline unsigned char GetClear(const StencilAction_1409BB800& tAction) { return tAction.nClear; }

template <class Attachment, class Action>
inline void SetBeginningAccess(D3D12_RENDER_PASS_BEGINNING_ACCESS& tAccess, const Attachment& tAttachment, const Action& tAction)
{
    tAccess.Type = g_000000014158E9A0[tAction.nLoad];
    if (tAction.nLoad == LOAD_CLEAR)
    {
        const View_1409BB800* pView = tAttachment.pView;
        tAccess.ClearValue = MakeClearValue(pView->GetFormat(), GetClear(tAction));
    }
}

// The subresource's parameters are a local here, as in the original: Direct3D reads them after they are gone.
template <class Attachment, class Action>
inline void SetEndingAccess(D3D12_RENDER_PASS_ENDING_ACCESS& tAccess, const Attachment& tAttachment, const Action& tAction)
{
    tAccess.Type = g_000000014158E9B0[tAction.nStore];
    if (tAction.nStore == STORE_RESOLVE || tAction.nStore == STORE_KEEP_AND_RESOLVE)
    {
        const View_1409BB800* pFrom = tAttachment.pView;
        const View_1409BB800* pTo = tAction.pResolve;
        D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_SUBRESOURCE_PARAMETERS tSubresource;
        tSubresource.SrcSubresource = pFrom->nSubresource;
        tSubresource.DstSubresource = pTo->nSubresource;
        tSubresource.DstX = 0;
        tSubresource.DstY = 0;
        tSubresource.SrcRect.left = 0;
        tSubresource.SrcRect.top = 0;
        tSubresource.SrcRect.right = pFrom->GetWidth();
        tSubresource.SrcRect.bottom = pFrom->GetHeight();
        D3D12_RENDER_PASS_ENDING_ACCESS_RESOLVE_PARAMETERS& tResolve = tAccess.Resolve;
        tResolve.pSrcResource = pFrom->pResource;
        tResolve.pDstResource = pTo->pResource;
        tResolve.SubresourceCount = 1;
        tResolve.pSubresourceParameters = &tSubresource;
        tResolve.Format = g_000000014158EB30[pTo->GetFormat()];
        tResolve.ResolveMode = 3;
        tResolve.PreserveResolveSource = tAction.nStore == STORE_KEEP_AND_RESOLVE;
    }
}

struct Device_1409BB800
{
    char aUnknown00[0x24];
    int nRenderPassTier;                    // 0x24
};
void sub_00000001409ABE20(void* pSet, Resource_1409BC690* pResidency);   // 0x00000001409ABE20
struct Barriers_1409BB800
{
    char aUnknown00[8];
    unsigned long long nCount;              // 0x08
    char aUnknown10[8];
};
struct Context_1409BB800
{
    char aUnknown000[0x28];
    Device_1409BB800* pDevice;              // 0x028
    ID3D12GraphicsCommandList4_1409BB800* pCommands;       // 0x030
    Barriers_1409BB800 tBarriers;           // 0x038
    char aUnknown050[8];
    void* pResidencySet;                    // 0x058
    char aUnknown060[8];
    ID3D12GraphicsCommandList4_1409BB800* pCommands1;      // 0x068
    char aUnknown070[0x10];
    ID3D12GraphicsCommandList4_1409BB800* pPassCommands;   // 0x080
    char aUnknown088[0x140];
    unsigned int nColors;                   // 0x1C8
    ColorAttachment_1409BB800 aColors[8];   // 0x1D0
    DepthAttachment_1409BB800 tDepth;       // 0x350
    bool bDepth;                            // 0x390
    bool bNativePass;                       // 0x391
    bool bSamplePositions;                  // 0x392

    void Flush()
    {
        if (tBarriers.nCount)
            sub_00000001409C4B20(reinterpret_cast<char*>(this));
    }
    void Touch(const View_1409BB800* pView)
    {
        if (pView->pResidency && pView->pResidency->pObject)
            sub_00000001409ABE20(pResidencySet, pView->pResidency);
    }
    void Discard(const View_1409BB800* pView)
    {
        D3D12_DISCARD_REGION tRegion = {};
        tRegion.FirstSubresource = pView->nSubresource;
        tRegion.NumSubresources = 1;
        pCommands->DiscardResource(pView->pResource, &tRegion);
    }
    void BeginPass(const PassDesc_1409BB800& tDesc);
};

// Starts a render pass: takes its attachments over, and hands them to Direct3D's own render pass where the device has
// one and no attachment is resolved at the end; otherwise it discards and clears them itself and binds them.
// 0x00000001409BB800
void Context_1409BB800::BeginPass(const PassDesc_1409BB800& tDesc)
{
    Flush();
    if (tDesc.pSamplePositions)
    {
        const unsigned int nSamples = 1 << tDesc.nSampleBits;
        D3D12_SAMPLE_POSITION aPositions[16];
        for (unsigned int i = 0; i < nSamples; ++i)
            aPositions[i] = ToD3D12(tDesc.pSamplePositions[i]);
        pCommands1->SetSamplePositions(nSamples, 1, aPositions);
        bSamplePositions = true;
    }
    else if (bSamplePositions)
    {
        pCommands1->SetSamplePositions(0, 0, nullptr);
        bSamplePositions = false;
    }

    nColors = tDesc.nColors;
    bDepth = false;
    for (unsigned int i = 0; i < nColors; ++i)
        aColors[i] = tDesc.pColors[i];
    // non-original: an empty loop that compiles to nothing, here and before the flag below. The original has loops there
    // that vanished; without them the registers of the flag and the alignment of the loops differ.
    for (unsigned int nOnce = 0; nOnce < 1; ++nOnce) {}
    if (tDesc.pDepth)
    {
        tDepth = *tDesc.pDepth;
        bDepth = true;
    }

    bNativePass = pPassCommands != nullptr;
    for (unsigned int nOnce = 0; nOnce < 1; ++nOnce) {}   // non-original, as above
    bNativePass &= pDevice->nRenderPassTier >= 1;
    for (unsigned int i = 0; i < nColors; ++i)
        bNativePass &= aColors[i].tAction.KeepsOnly();
    if (bDepth)
    {
        bNativePass &= tDepth.tDepth.KeepsOnly();
        bNativePass &= tDepth.tStencil.KeepsOnly();
    }

    if (bNativePass)
    {
        D3D12_RENDER_PASS_RENDER_TARGET_DESC aTargets[8];
        for (unsigned int i = 0; i < nColors; ++i)
        {
            const ColorAttachment_1409BB800& tColor = aColors[i];
            D3D12_RENDER_PASS_RENDER_TARGET_DESC& tTarget = aTargets[i];
            tTarget.cpuDescriptor = tColor.pView->tHandle;
            SetBeginningAccess(tTarget.BeginningAccess, tColor, tColor.tAction);
            SetEndingAccess(tTarget.EndingAccess, tColor, tColor.tAction);
        }
        D3D12_RENDER_PASS_DEPTH_STENCIL_DESC tDepthDesc;
        if (bDepth)
        {
            tDepthDesc.cpuDescriptor = tDepth.pView->tHandle;
            SetBeginningAccess(tDepthDesc.DepthBeginningAccess, tDepth, tDepth.tDepth);
            SetEndingAccess(tDepthDesc.DepthEndingAccess, tDepth, tDepth.tDepth);
            SetBeginningAccess(tDepthDesc.StencilBeginningAccess, tDepth, tDepth.tStencil);
            SetEndingAccess(tDepthDesc.StencilEndingAccess, tDepth, tDepth.tStencil);
        }
        pPassCommands->BeginRenderPass(nColors, aTargets, bDepth ? &tDepthDesc : nullptr, 1);
    }
    else
    {
        const CpuHandle_1409BB800* pDepthHandle = nullptr;
        CpuHandle_1409BB800 aHandles[8];
        for (unsigned int i = 0; i < nColors; ++i)
        {
            const ColorAttachment_1409BB800& tColor = aColors[i];
            const View_1409BB800* pView = tColor.pView;
            aHandles[i] = pView->tHandle;
            if (pView->pResource)
            {
                if (tColor.tAction.nLoad == LOAD_DISCARD)
                    Discard(pView);
                else if (tColor.tAction.nLoad == LOAD_CLEAR)
                    pCommands->ClearRenderTargetView(pView->tHandle, tColor.tAction.aClear, 0, nullptr);
            }
        }
        if (bDepth)
        {
            const View_1409BB800* pView = tDepth.pView;
            pDepthHandle = &pView->tHandle;
            if (tDepth.tDepth.nLoad == LOAD_DISCARD && tDepth.tStencil.nLoad == LOAD_DISCARD)
                Discard(pView);
            unsigned int nFlags = 0;
            if (tDepth.tDepth.nLoad == LOAD_CLEAR)
                nFlags |= 1;
            if (tDepth.tStencil.nLoad == LOAD_CLEAR)
                nFlags |= 2;
            if (nFlags)
                pCommands->ClearDepthStencilView(pView->tHandle, nFlags, tDepth.tDepth.fClear, tDepth.tStencil.nClear, 0, nullptr);
        }
        pCommands->OMSetRenderTargets(tDesc.nColors, aHandles, 0, pDepthHandle);
    }

    for (unsigned int i = 0; i < nColors; ++i)
        Touch(aColors[i].pView);
    if (bDepth)
        Touch(tDepth.pView);
}
