#include <d3d11.h>
#include <dxgi1_5.h>
#include <string.h>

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

struct Device_1409A87E0
{
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();  virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36();
    virtual long QuerySupport(unsigned int nFormat, unsigned int* pSupport);
    virtual void Enable(unsigned int nFormat);
};
struct Owner_1409A87E0
{
    char unk0x00[0x28];
    Device_1409A87E0* pDevice;   // 0x28
};
extern const unsigned int g_000000014158E8C0[];   // 0x000000014158E8C0

// 0x00000001409A87E0
static __declspec(noinline) void sub_00000001409A87E0(unsigned long long nSupport, Owner_1409A87E0* pOwner, unsigned char nSlot)
{
    if (pOwner->pDevice)
    {
        unsigned int nFormat = g_000000014158E8C0[nSlot];
        if (pOwner->pDevice->QuerySupport(nFormat, (unsigned int*)&nSupport) >= 0 && (nSupport & 1))
            pOwner->pDevice->Enable(nFormat);
    }
}
struct Device_1409A84E0;
struct Window_1409A8840;
struct HdrInfo_1409A8840
{
    bool bHdr;                              // 0x00
    float fMinLuminance;                    // 0x04
    float fMaxLuminance;                    // 0x08
    float fMaxFullFrameLuminance;           // 0x0C
    float aRedPrimary[2];                   // 0x10
    float aGreenPrimary[2];                 // 0x18
    float aBluePrimary[2];                  // 0x20
    float aWhitePoint[2];                   // 0x28
};
void sub_00000001409A8840(Device_1409A84E0* pThis, Window_1409A8840* pWindow, HdrInfo_1409A8840* pInfo);   // 0x00000001409A8840

extern const DXGI_SCALING g_000000014158E8D8[];   // 0x000000014158E8D8
extern const DXGI_FORMAT g_000000014158E6A0[];   // 0x000000014158E6A0

// A swap chain can't have an sRGB format of its own
inline DXGI_FORMAT GetSwapChainFormat_1409A5410(unsigned char nFormat)
{
    switch (nFormat)
    {
    case 0x20:
        return DXGI_FORMAT_R8G8B8A8_UNORM;
    case 0x25:
        return DXGI_FORMAT_B8G8R8A8_UNORM;
    default:
        return g_000000014158E6A0[nFormat];
    }
}

inline DXGI_RATIONAL ToRational_1409A5410(unsigned int nNumerator, unsigned int nDenominator)
{
    DXGI_RATIONAL tRational;
    tRational.Numerator = nNumerator;
    tRational.Denominator = nDenominator;
    return tRational;
}

struct FullscreenMode_1409A5410
{
    char unk00[0x0C];
    unsigned int nRefreshNumerator;         // 0x0C
    unsigned int nRefreshDenominator;       // 0x10
    char unk14[4];
    DXGI_MODE_DESC tMode;                   // 0x18
};
struct SwapChainDesc_1409A5410
{
    HWND hWnd;                              // 0x00
    const FullscreenMode_1409A5410* pFullscreen;  // 0x08
    char unk10[8];
    unsigned int nWidth;                    // 0x18
    unsigned int nHeight;                   // 0x1C
    unsigned int nFlags;                    // 0x20
    unsigned char nFormat;                  // 0x24
    unsigned char nColorSpace;              // 0x25
    unsigned int nBuffers;                  // 0x28
    unsigned int nSyncInterval;             // 0x2C
    unsigned int nUsage;                    // 0x30
    unsigned char nScaling;                 // 0x34
};
struct SwapChain_1409A5410
{
    IDXGISwapChain* pSwapChain;             // 0x00
    HWND hWnd;                              // 0x08
    IDXGISwapChain1* pSwapChain1;           // 0x10
    IDXGISwapChain2* pSwapChain2;           // 0x18
    IDXGISwapChain3* pSwapChain3;           // 0x20
    IDXGISwapChain4* pSwapChain4;           // 0x28
    HANDLE hWaitable;                       // 0x30
    bool bFullscreen;                       // 0x38
    bool bCommandQueue;                     // 0x39
    unsigned int n3C;                       // 0x3C
    RECT tClient;                           // 0x40
    unsigned int nSyncInterval;             // 0x50
    HdrInfo_1409A8840 tHdr;                 // 0x54
};

struct Instance_1409A5410
{
    char unk00[0x48];
    IDXGIFactory1* pFactory;                // 0x48
    IDXGIFactory2* pFactory2;               // 0x50
    IDXGIFactory3* pFactory3;               // 0x58
    char unk60[0x78 - 0x60];
    unsigned int n78;                       // 0x78
    char unk7C[4];
    bool bTearingSupported;                 // 0x80
    char unk81[0xD8 - 0x81];
    bool bPresentSaved;                     // 0xD8
    unsigned char abPresent[32];            // 0xD9

    // Keeps the first bytes of Present, to see later whether something has hooked it
    void SavePresent(void* pSwapChain)
    {
        if (!bPresentSaved)
        {
            memcpy(abPresent, (*(void***)pSwapChain)[8], sizeof(abPresent));
            bPresentSaved = true;
        }
    }

    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    Error_1409D5910 InitSwapChain(SwapChain_1409A5410* pSwapChain, const SwapChainDesc_1409A5410* pDesc, IUnknown* pDevice, unsigned int nMaxLatency);
};

// pm_dxgi::Instance::InitSwapChain
// 0x00000001409A5410
Error_1409D5910 Instance_1409A5410::InitSwapChain(SwapChain_1409A5410* pSwapChain, const SwapChainDesc_1409A5410* pDesc, IUnknown* pDevice, unsigned int nMaxLatency)
{
    pSwapChain->hWnd = pDesc->hWnd;
    pSwapChain->nSyncInterval = pDesc->nSyncInterval;
    const FullscreenMode_1409A5410* pFullscreen = pDesc->pFullscreen;
    pSwapChain->n3C = n78;
    pSwapChain->bFullscreen = pDesc->pFullscreen != nullptr;
    ID3D11Device* pDevice11 = nullptr;
    pSwapChain->bCommandQueue = pDevice->QueryInterface(__uuidof(ID3D11Device), (void**)&pDevice11) < 0;
    if (pDevice11)
    {
        pDevice11->Release();
        pDevice11 = nullptr;
    }

    DXGI_USAGE nUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    if (pDesc->nUsage & 1)
        nUsage |= DXGI_USAGE_SHADER_INPUT;
    if (pDesc->nUsage & 2)
        nUsage |= DXGI_USAGE_UNORDERED_ACCESS;
    bool bWaitable = false;
    if (pFactory3 && pSwapChain->bCommandQueue)
        bWaitable = true;

    if (pFactory2)
    {
        const DXGI_SWAP_EFFECT nEffect = bTearingSupported && pSwapChain->bCommandQueue ? DXGI_SWAP_EFFECT_FLIP_DISCARD : DXGI_SWAP_EFFECT_DISCARD;
        DXGI_SCALING nScaling = g_000000014158E8D8[pDesc->nScaling];
        if (nEffect != DXGI_SWAP_EFFECT_FLIP_DISCARD && nEffect != DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL)
            nScaling = DXGI_SCALING_STRETCH;
        DXGI_SWAP_CHAIN_DESC1 tDesc = {};
        tDesc.Width = pDesc->nWidth;
        tDesc.Height = pDesc->nHeight;
        tDesc.Format = GetSwapChainFormat_1409A5410(pDesc->nFormat);
        tDesc.Stereo = FALSE;
        tDesc.SampleDesc.Count = 1;
        tDesc.SampleDesc.Quality = 0;
        tDesc.BufferUsage = nUsage;
        tDesc.BufferCount = pDesc->nBuffers;
        tDesc.Scaling = nScaling;
        tDesc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
        tDesc.SwapEffect = nEffect;
        tDesc.Flags = 0;
        if (pDesc->nFlags & 1)
            tDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
        if (bWaitable)
            tDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
        if (bTearingSupported && nEffect == DXGI_SWAP_EFFECT_FLIP_DISCARD)
            tDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
        DXGI_SWAP_CHAIN_FULLSCREEN_DESC tFullscreen;
        if (pFullscreen)
        {
            tFullscreen.Windowed = FALSE;
            tFullscreen.RefreshRate = ToRational_1409A5410(pFullscreen->nRefreshNumerator, pFullscreen->nRefreshDenominator);
            tFullscreen.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
            tFullscreen.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
            if (GetForegroundWindow() != pDesc->hWnd)
            {
                ShowWindow(pDesc->hWnd, SW_MINIMIZE);
                ShowWindow(pDesc->hWnd, SW_RESTORE);
            }
        }
        const HRESULT hResult = pFactory2->CreateSwapChainForHwnd(pDevice, pDesc->hWnd, &tDesc, pDesc->pFullscreen ? &tFullscreen : nullptr, nullptr, &pSwapChain->pSwapChain1);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dxgi::Instance::InitSwapChain", MakeError_1409D5910(hResult), "CreateSwapChainForHwnd Failed");
        SavePresent(pSwapChain->pSwapChain1);
        pSwapChain->pSwapChain = pSwapChain->pSwapChain1;
        pSwapChain->pSwapChain->AddRef();
    }
    else
    {
        DXGI_SWAP_CHAIN_DESC tDesc = {};
        tDesc.SampleDesc.Count = 1;
        tDesc.SampleDesc.Quality = 0;
        tDesc.BufferUsage = nUsage;
        tDesc.BufferCount = pDesc->nBuffers;
        tDesc.OutputWindow = pDesc->hWnd;
        tDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
        tDesc.Flags = 0;
        if (pDesc->nFlags & 1)
            tDesc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
        if (pFullscreen)
        {
            tDesc.BufferDesc = pFullscreen->tMode;
            tDesc.Windowed = FALSE;
        }
        else
        {
            tDesc.BufferDesc.Format = GetSwapChainFormat_1409A5410(pDesc->nFormat);
            tDesc.Windowed = TRUE;
        }
        const HRESULT hResult = pFactory->CreateSwapChain(pDevice, &tDesc, &pSwapChain->pSwapChain);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dxgi::Instance::InitSwapChain", MakeError_1409D5910(hResult), "CreateSwapChain Failed");
        SavePresent(pSwapChain->pSwapChain);
        pSwapChain->pSwapChain->QueryInterface(__uuidof(IDXGISwapChain1), (void**)&pSwapChain->pSwapChain1);
    }
    pSwapChain->pSwapChain->QueryInterface(__uuidof(IDXGISwapChain2), (void**)&pSwapChain->pSwapChain2);
    pSwapChain->pSwapChain->QueryInterface(__uuidof(IDXGISwapChain3), (void**)&pSwapChain->pSwapChain3);
    pSwapChain->pSwapChain->QueryInterface(__uuidof(IDXGISwapChain4), (void**)&pSwapChain->pSwapChain4);
    pFactory->MakeWindowAssociation(pDesc->hWnd, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_PRINT_SCREEN);
    if (bWaitable)
        pSwapChain->hWaitable = pSwapChain->pSwapChain2->GetFrameLatencyWaitableObject();
    if (pSwapChain->hWaitable)
    {
        const HRESULT hResult = pSwapChain->pSwapChain2->SetMaximumFrameLatency(nMaxLatency);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dxgi::Instance::InitSwapChain", MakeError_1409D5910(hResult), "SetMaximumFrameLatency Failed");
    }
    GetClientRect(pSwapChain->hWnd, &pSwapChain->tClient);
    sub_00000001409A87E0((unsigned long long)this, (Owner_1409A87E0*)pSwapChain, pDesc->nColorSpace);
    sub_00000001409A8840((Device_1409A84E0*)this, (Window_1409A8840*)pSwapChain, &pSwapChain->tHdr);
    return Error_1409D5910(0);
}
