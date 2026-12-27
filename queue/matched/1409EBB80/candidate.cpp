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

// The Windows and Direct3D 12 types, as their headers have them
struct HWND__;
struct tagRECT { long left, top, right, bottom; };
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND__* hWnd, tagRECT* pRect);

struct D3D12_RESOURCE_DESC
{
    int Dimension;                              // 0x00
    unsigned long long Alignment;               // 0x08
    unsigned long long Width;                   // 0x10
    unsigned int Height;                        // 0x18
    unsigned short DepthOrArraySize;            // 0x1C
    unsigned short MipLevels;                   // 0x1E
    int Format;                                 // 0x20
    unsigned int nSampleCount;                  // 0x24
    unsigned int nSampleQuality;                // 0x28
    int Layout;                                 // 0x2C
    int Flags;                                  // 0x30
};
struct _GUID { unsigned int Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern const _GUID g_0000000141679800;   // 0x0000000141679800

struct ID3D12Resource_1409EBB80
{
    virtual void Slot0();
    virtual unsigned long AddRef();   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual D3D12_RESOURCE_DESC GetDesc();   // 0x50
};
struct IDXGISwapChain_1409EBB80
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
    virtual long GetBuffer(unsigned int nBuffer, const _GUID& riid, void** ppSurface);   // 0x48
};

// A texture's description, as the caller gives it
struct TextureDesc_1409EBB80
{
    unsigned char nType;                        // 0x00 (2 is a plain 2D texture)
    unsigned int nUsage;                        // 0x04
    unsigned char nFormat;                      // 0x08
    unsigned char n09;                          // 0x09
    unsigned char n0A;                          // 0x0A
    unsigned int n0C;                           // 0x0C
    unsigned int n10;                           // 0x10
    unsigned int nWidth;                        // 0x14
    unsigned int nHeight;                       // 0x18
    unsigned int nDepth;                        // 0x1C
    unsigned int nArraySize;                    // 0x20
    unsigned int nMips;                         // 0x24
    unsigned char nSamples;                     // 0x28
    float fClearRed;                            // 0x2C
    float fClearGreen;                          // 0x30
    float fClearBlue;                           // 0x34
    float fClearAlpha;                          // 0x38
    bool b3C;                                   // 0x3C
    bool b3D;                                   // 0x3D
    bool b3E;                                   // 0x3E

    TextureDesc_1409EBB80()
    {
        nType = 2;
        nUsage = 9;
        nFormat = 31;
        n09 = 0;
        n0A = 0;
        nWidth = 0;
        nHeight = 0;
        nDepth = 1;
        nArraySize = 1;
        nMips = 1;
        nSamples = 0;
        // non-original: the four floats are cleared as a block; as an array or a nested struct they would move the
        // description next to the /GS cookie
        memset(&fClearRed, 0, 4 * sizeof(float));
        b3C = false;
        b3D = false;
        b3E = false;
    }
};
struct PackedTextureDesc_1409EBB80 { unsigned int n00, n04, n08; };
struct Texture_1409EBB80
{
    unsigned int nId;                           // 0x00
    ID3D12Resource_1409EBB80* pResource;              // 0x08
    PackedTextureDesc_1409EBB80 tDesc;                // 0x10
    char unk1C[0x68 - 0x1C];
};
struct SwapChainBuffer_1409EBB80
{
    Texture_1409EBB80 tTexture;                       // 0x000
    char unk068[0x110 - 0x68];
};
struct SwapChain_1409EBB80
{
    unsigned int nId;                           // 0x000
    IDXGISwapChain_1409EBB80* pSwapChain;             // 0x008
    char unk010[0xA8 - 0x10];
    SwapChainBuffer_1409EBB80 aBuffers[1];            // 0x0A8
};
struct SwapChainDesc_1409EBB80
{
    HWND__* hWindow;                            // 0x00
    char unk08[0x18 - 0x8];
    unsigned int nWidth;                        // 0x18
    unsigned int nHeight;                       // 0x1C
    char unk20[0x24 - 0x20];
    unsigned char nFormat;                      // 0x24
    char unk25[0x30 - 0x25];
    unsigned int nUsage;                        // 0x30
};
void sub_00000001409ABC60(PackedTextureDesc_1409EBB80* pPacked, const TextureDesc_1409EBB80* pDesc);   // 0x00000001409ABC60
// iblis: differs the same two structures with their fields named; with byte padding the description would move on the stack

struct Device_1409EBB80
{
    char unk000[0x70];
    void* pCaptureDevice;                       // 0x070 (set when there is no real swap chain)

    Error_1409D5910 sub_00000001409AF6D0(long hResult);   // 0x00000001409AF6D0
    Error_1409D5910 sub_00000001409B8EE0(const TextureDesc_1409EBB80* pDesc, unsigned char nState, Texture_1409EBB80* pTexture, bool b5);   // 0x00000001409B8EE0
    Error_1409D5910 CreateSwapChainTexture(SwapChain_1409EBB80* pSwapChain, const SwapChainDesc_1409EBB80* pDesc, unsigned int nBuffer);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// pm_dx12::Device::CreateSwapChainTexture: takes one back buffer from the swap chain; without a real swap chain all
// the buffers share one ordinary texture.
// 0x00000001409EBB80
Error_1409D5910 Device_1409EBB80::CreateSwapChainTexture(SwapChain_1409EBB80* pSwapChain, const SwapChainDesc_1409EBB80* pDesc, unsigned int nBuffer)
{
    Texture_1409EBB80* pTexture = &pSwapChain->aBuffers[nBuffer].tTexture;
    if (pCaptureDevice)
    {
        unsigned int nWidth, nHeight;
        if (!pDesc->nWidth && !pDesc->nHeight)
        {
            tagRECT tRect;
            GetClientRect(pDesc->hWindow, &tRect);
            nWidth = tRect.right - tRect.left;
            nHeight = tRect.bottom - tRect.top;
        }
        else
        {
            nWidth = pDesc->nWidth;
            nHeight = pDesc->nHeight;
        }
        if (nBuffer == 0)
        {
            TextureDesc_1409EBB80 tDesc;
            tDesc.nUsage = pDesc->nUsage;
            tDesc.nFormat = pDesc->nFormat;
            tDesc.nWidth = nWidth;
            tDesc.nHeight = nHeight;
            Error_1409D5910 tError = sub_00000001409B8EE0(&tDesc, 10, pTexture, false);
            if (tError.nCode)
                return sub_00000001409A2A10(2, "pm_dx12::Device::CreateSwapChainTexture", tError, "InitTexture Failed");
        }
        else
        {
            *pTexture = pSwapChain->aBuffers[0].tTexture;
            pTexture->pResource->AddRef();
        }
    }
    else
    {
        const long hResult = pSwapChain->pSwapChain->GetBuffer(nBuffer, g_0000000141679800, (void**)&pTexture->pResource);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dx12::Device::CreateSwapChainTexture", sub_00000001409AF6D0(hResult), "GetBuffer Failed");
        const D3D12_RESOURCE_DESC tResourceDesc = pTexture->pResource->GetDesc();
        TextureDesc_1409EBB80 tDesc;
        tDesc.nUsage = pDesc->nUsage;
        tDesc.nFormat = pDesc->nFormat;
        tDesc.nWidth = (unsigned int)tResourceDesc.Width;
        tDesc.nHeight = tResourceDesc.Height;
        sub_00000001409ABC60(&pTexture->tDesc, &tDesc);
    }
    return Error_1409D5910(0);
}
