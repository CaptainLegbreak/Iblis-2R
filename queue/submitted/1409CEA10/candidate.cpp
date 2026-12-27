#include <intrin.h>
#include <string.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

inline long NextId_1409CEA10()
{
    const long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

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

// The Direct3D 11 types, as d3d11.h has them
struct D3D11_TEXTURE1D_DESC
{
    unsigned int Width;                         // 0x00
    unsigned int MipLevels;                     // 0x04
    unsigned int ArraySize;                     // 0x08
    int Format;                                 // 0x0C
    int Usage;                                  // 0x10
    unsigned int BindFlags;                     // 0x14
    unsigned int CPUAccessFlags;                // 0x18
    unsigned int MiscFlags;                     // 0x1C
};
struct DXGI_SAMPLE_DESC
{
    unsigned int Count;                         // 0x00
    unsigned int Quality;                       // 0x04
};
struct D3D11_TEXTURE2D_DESC
{
    unsigned int Width;                         // 0x00
    unsigned int Height;                        // 0x04
    unsigned int MipLevels;                     // 0x08
    unsigned int ArraySize;                     // 0x0C
    int Format;                                 // 0x10
    DXGI_SAMPLE_DESC SampleDesc;                // 0x14
    int Usage;                                  // 0x1C
    unsigned int BindFlags;                     // 0x20
    unsigned int CPUAccessFlags;                // 0x24
    unsigned int MiscFlags;                     // 0x28
};
struct D3D11_TEXTURE3D_DESC
{
    unsigned int Width;                         // 0x00
    unsigned int Height;                        // 0x04
    unsigned int Depth;                         // 0x08
    unsigned int MipLevels;                     // 0x0C
    int Format;                                 // 0x10
    int Usage;                                  // 0x14
    unsigned int BindFlags;                     // 0x18
    unsigned int CPUAccessFlags;                // 0x1C
    unsigned int MiscFlags;                     // 0x20
};
struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ID3D11Device_1409CEA10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual long CreateTexture1D(const D3D11_TEXTURE1D_DESC* pDesc, const void* pInitialData, IUnknown_1409CB600** ppTexture);   // 0x20
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const void* pInitialData, IUnknown_1409CB600** ppTexture);   // 0x28
    virtual long CreateTexture3D(const D3D11_TEXTURE3D_DESC* pDesc, const void* pInitialData, IUnknown_1409CB600** ppTexture);   // 0x30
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
    virtual long GetDeviceRemovedReason();   // 0x138
};

// A texture's description, as the caller gives it
struct TextureDesc_1409CEA10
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
    bool bTypedFormat;                          // 0x3C
    bool b3D;                                   // 0x3D
    bool b3E;                                   // 0x3E
};
// The same description, packed
struct PackedTextureDesc_1409CEA10
{
    unsigned short nWidthMinusOne;              // 0x00
    unsigned short nHeightMinusOne;             // 0x02
    unsigned int nType : 4;                     // 0x04
    unsigned int nFormat : 8;
    unsigned int nDepthMinusOne : 11;
    unsigned int nMipsMinusOne : 4;
    unsigned int nSamples : 3;
    unsigned int nReserved : 2;
    unsigned int nUsage : 5;                    // 0x08
    unsigned int bTypedFormat : 1;
    unsigned int b3D : 1;
    unsigned int b3E : 1;
    unsigned int nReserved2 : 24;
};
struct Texture_1409CEA10
{
    long nId = NextId_1409CEA10();                    // 0x00
    IUnknown_1409CB600* pResource = nullptr;    // 0x08
    PackedTextureDesc_1409CEA10 tDesc = {};           // 0x10

    Texture_1409CEA10() = default;
};
// In this unit because the caller keeps a value in r11 across the call.
// 0x00000001409ABC60
static __declspec(noinline) void sub_00000001409ABC60(PackedTextureDesc_1409CEA10* pOut, const TextureDesc_1409CEA10* pIn)
// iblis: differs the same two structures with their fields named
{
    pOut->nWidthMinusOne = pIn->nWidth - 1;
    pOut->nHeightMinusOne = pIn->nHeight - 1;
    pOut->nType = pIn->nType;
    pOut->nFormat = pIn->nFormat;
    pOut->nDepthMinusOne = (pIn->nType == 8 ? pIn->nDepth : pIn->nArraySize) - 1;
    pOut->nMipsMinusOne = pIn->nMips - 1;
    pOut->nSamples = pIn->nSamples;
    pOut->nUsage = pIn->nUsage;
    pOut->bTypedFormat = pIn->bTypedFormat;
    pOut->b3D = pIn->b3D;
    pOut->b3E = pIn->b3E;
}

extern const unsigned int g_0000000141590210[];   // 0x0000000141590210
extern const int g_000000014158F410[];   // 0x000000014158F410
extern const int g_000000014158F1F0[];   // 0x000000014158F1F0

inline unsigned int DepthFlag_1409CEA10(unsigned char nFormat) { return g_0000000141590210[nFormat] & 0x20; }

inline bool IsCubeType_1409CEA10(unsigned char nType)
{
    switch (nType)
    {
    case 6:
    case 7:
        return true;
    }
    return false;
}

inline unsigned int SliceCount_1409CEA10(unsigned char nType, unsigned int nCount)
{
    return IsCubeType_1409CEA10(nType) ? nCount * 6 : nCount;
}

inline int GetTextureFormat_1409CEA10(const TextureDesc_1409CEA10& tDesc)
{
    return !tDesc.bTypedFormat && (!DepthFlag_1409CEA10(tDesc.nFormat) || !(tDesc.nUsage & 1)) ? g_000000014158F410[tDesc.nFormat] : g_000000014158F1F0[tDesc.nFormat];
}

inline unsigned int GetBindFlags_1409CEA10(const TextureDesc_1409CEA10& tDesc)
{
    unsigned int nFlags = 0;
    if (tDesc.nUsage & 1)
        nFlags |= 8;
    if (tDesc.nUsage & 2)
        nFlags |= 0x80;
    if (tDesc.nUsage & 4)
        nFlags |= DepthFlag_1409CEA10(tDesc.nFormat) ? 0x40 : 0x20;
    return nFlags;
}

inline void FillDesc_1409CEA10(D3D11_TEXTURE1D_DESC* pOut, const TextureDesc_1409CEA10& tDesc)
{
    pOut->Width = tDesc.nWidth;
    pOut->MipLevels = tDesc.nMips;
    pOut->ArraySize = tDesc.nArraySize;
    pOut->Format = GetTextureFormat_1409CEA10(tDesc);
    pOut->Usage = 0;
    pOut->BindFlags = GetBindFlags_1409CEA10(tDesc);
}

inline void FillDesc_1409CEA10(D3D11_TEXTURE2D_DESC* pOut, const TextureDesc_1409CEA10& tDesc)
{
    pOut->Width = tDesc.nWidth;
    pOut->Height = tDesc.nHeight;
    pOut->MipLevels = tDesc.nMips;
    pOut->ArraySize = SliceCount_1409CEA10(tDesc.nType, tDesc.nArraySize);
    pOut->Format = GetTextureFormat_1409CEA10(tDesc);
    pOut->SampleDesc.Count = 1 << tDesc.nSamples;
    pOut->Usage = 0;
    pOut->BindFlags = GetBindFlags_1409CEA10(tDesc);
    pOut->MiscFlags = 0;
    if (IsCubeType_1409CEA10(tDesc.nType))
        pOut->MiscFlags |= 4;
}

inline void FillDesc_1409CEA10(D3D11_TEXTURE3D_DESC* pOut, const TextureDesc_1409CEA10& tDesc)
{
    pOut->Width = tDesc.nWidth;
    pOut->Height = tDesc.nHeight;
    pOut->Depth = tDesc.nDepth;
    pOut->MipLevels = tDesc.nMips;
    pOut->Format = GetTextureFormat_1409CEA10(tDesc);
    pOut->Usage = 0;
    pOut->BindFlags = GetBindFlags_1409CEA10(tDesc);
}

struct Device_1409CEA10
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;            // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CEA10* pDevice;                  // 0x058

    __forceinline Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    void DestroyTexture(Texture_1409CEA10* pTexture)
    {
        if (pTexture)
        {
            if (pTexture->pResource)
            {
                pTexture->pResource->Release();
                pTexture->pResource = nullptr;
            }
            pAllocator->Free(pTexture);
        }
    }
    Error_1409D5910 CreateTexture(const TextureDesc_1409CEA10* pDesc, unsigned char nInitialState, Texture_1409CEA10** ppTexture);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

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

// pm_dx11::Device::CreateTexture: a 1D, 2D (cube maps too) or 3D texture from its description.
// 0x00000001409CEA10
Error_1409D5910 Device_1409CEA10::CreateTexture(const TextureDesc_1409CEA10* pDesc, unsigned char nInitialState, Texture_1409CEA10** ppTexture)
{
    Texture_1409CEA10* pTexture = new (pAllocator->Allocate(sizeof(Texture_1409CEA10), 8)) Texture_1409CEA10();
    auto tClean = [&] { DestroyTexture(pTexture); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    sub_00000001409ABC60(&pTexture->tDesc, pDesc);
    switch (pDesc->nType)
    {
    case 0:
    case 1:
    {
        D3D11_TEXTURE1D_DESC tTexture = {};
        FillDesc_1409CEA10(&tTexture, *pDesc);
        IUnknown_1409CB600* pResource;
        const long hResult = pDevice->CreateTexture1D(&tTexture, nullptr, &pResource);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTexture", MakeResult(hResult), "CreateTexture1D Failed");
        pTexture->pResource = pResource;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    {
        D3D11_TEXTURE2D_DESC tTexture = {};
        FillDesc_1409CEA10(&tTexture, *pDesc);
        IUnknown_1409CB600* pResource;
        const long hResult = pDevice->CreateTexture2D(&tTexture, nullptr, &pResource);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTexture", MakeResult(hResult), "CreateTexture2D Failed");
        pTexture->pResource = pResource;
        break;
    }
    case 8:
    {
        D3D11_TEXTURE3D_DESC tTexture = {};
        FillDesc_1409CEA10(&tTexture, *pDesc);
        IUnknown_1409CB600* pResource;
        const long hResult = pDevice->CreateTexture3D(&tTexture, nullptr, &pResource);
        if (hResult < 0)
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTexture", MakeResult(hResult), "CreateTexture3D Failed");
        pTexture->pResource = pResource;
        break;
    }
    }
    *ppTexture = pTexture;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
