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

inline long NextId_1409CE640()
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
struct _GUID { unsigned int Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern const _GUID g_000000014167C340;   // 0x000000014167C340

struct ID3D11Resource_1409CE640
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void GetType(int* pResourceDimension);   // 0x38
};
struct ID3D11Texture1D_1409CE640 : ID3D11Resource_1409CE640
{
    virtual void SetEvictionPriority(unsigned int nPriority);
    virtual unsigned int GetEvictionPriority();
    virtual void GetDesc(D3D11_TEXTURE1D_DESC* pDesc);   // 0x50
};
struct ID3D11Texture2D_1409CE640 : ID3D11Resource_1409CE640
{
    virtual void SetEvictionPriority(unsigned int nPriority);
    virtual unsigned int GetEvictionPriority();
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc);   // 0x50
};
struct ID3D11Texture3D_1409CE640 : ID3D11Resource_1409CE640
{
    virtual void SetEvictionPriority(unsigned int nPriority);
    virtual unsigned int GetEvictionPriority();
    virtual void GetDesc(D3D11_TEXTURE3D_DESC* pDesc);   // 0x50
};

struct ID3D11Device_1409CE640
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
    virtual long OpenSharedResource(void* hResource, const _GUID& riid, void** ppResource);   // 0xE0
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
struct TextureDesc_1409CE640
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
    bool bTypedFormat;                                   // 0x3C
    bool b3D;                                   // 0x3D
    bool b3E;                                   // 0x3E

    TextureDesc_1409CE640()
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
        bTypedFormat = false;
        b3D = false;
        b3E = false;
    }
};
// The same description, packed
struct PackedTextureDesc_1409CE640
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
struct Texture_1409CE640
{
    long nId = NextId_1409CE640();                    // 0x00
    ID3D11Resource_1409CE640* pResource = nullptr;    // 0x08
    PackedTextureDesc_1409CE640 tDesc = {};           // 0x10

    Texture_1409CE640() = default;
};
struct SharedTextureDesc_1409CE640
{
    void* hShared;                              // 0x00
    const char* szName;                         // 0x08
};
// In this unit because the caller keeps a value in r11 across the call.
// 0x00000001409ABC60
static __declspec(noinline) void sub_00000001409ABC60(PackedTextureDesc_1409CE640* pOut, const TextureDesc_1409CE640* pIn)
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

// In this unit because the caller keeps a value in r8 across the call.
// 0x00000001409C7A20
static __declspec(noinline) unsigned char sub_00000001409C7A20(int nCode)
{
    switch (nCode)
    {
    case 61:
        return 1;
    case 63:
        return 3;
    case 62:
        return 4;
    case 64:
        return 5;
    case 65:
        return 6;
    case 56:
        return 7;
    case 58:
        return 8;
    case 57:
        return 9;
    case 59:
        return 10;
    case 54:
        return 11;
    case 49:
        return 12;
    case 51:
        return 14;
    case 50:
        return 15;
    case 52:
        return 16;
    case 115:
        return 18;
    case 85:
        return 20;
    case 86:
        return 22;
    case 42:
        return 23;
    case 43:
        return 24;
    case 41:
        return 25;
    case 35:
        return 26;
    case 37:
        return 27;
    case 36:
        return 28;
    case 38:
        return 29;
    case 34:
        return 30;
    case 28:
        return 31;
    case 29:
        return 32;
    case 31:
        return 33;
    case 30:
        return 34;
    case 32:
        return 35;
    case 87:
        return 36;
    case 91:
        return 37;
    case 24:
        return 38;
    case 25:
        return 39;
    case 26:
        return 41;
    case 67:
        return 42;
    case 17:
        return 43;
    case 18:
        return 44;
    case 16:
        return 45;
    case 11:
        return 46;
    case 13:
        return 47;
    case 12:
        return 48;
    case 14:
        return 49;
    case 10:
        return 50;
    case 7:
        return 51;
    case 8:
        return 52;
    case 6:
        return 53;
    case 3:
        return 54;
    case 4:
        return 55;
    case 2:
        return 56;
    case 71:
        return 57;
    case 72:
        return 58;
    case 74:
        return 59;
    case 75:
        return 60;
    case 77:
        return 61;
    case 78:
        return 62;
    case 80:
        return 63;
    case 81:
        return 64;
    case 83:
        return 65;
    case 84:
        return 66;
    case 96:
        return 67;
    case 95:
        return 68;
    case 98:
        return 69;
    case 99:
        return 70;
    case 55:
        return 131;
    case 40:
        return 132;
    case 45:
        return 134;
    case 20:
        return 135;
    case 0:
    default:
        return 0;
    }
}

inline unsigned char ToSampleCount_1409CE640(unsigned int nSamples)
{
    if (nSamples >= 16)
        return 4;
    if (nSamples >= 8)
        return 3;
    if (nSamples >= 4)
        return 2;
    if (nSamples >= 2)
        return 1;
    return 0;
}

struct Device_1409CE640
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;            // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CE640* pDevice;                  // 0x058

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    void DestroyTexture(Texture_1409CE640* pTexture)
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
    Error_1409D5910 CreateTexture(const SharedTextureDesc_1409CE640* pDesc, Texture_1409CE640** ppTexture);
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

// pm_dx11::Device::CreateTexture, from a texture that another device shares: opens it and reads its description back.
// 0x00000001409CE640
Error_1409D5910 Device_1409CE640::CreateTexture(const SharedTextureDesc_1409CE640* pDesc, Texture_1409CE640** ppTexture)
{
    Texture_1409CE640* pTexture = new (pAllocator->Allocate(sizeof(Texture_1409CE640), 8)) Texture_1409CE640();
    auto tClean = [&] { DestroyTexture(pTexture); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    ID3D11Resource_1409CE640* pResource = nullptr;
    const long hResult = pDevice->OpenSharedResource(pDesc->hShared, g_000000014167C340, (void**)&pResource);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTexture", MakeResult(hResult), "OpenSharedResource Failed");
    pTexture->pResource = pResource;
    TextureDesc_1409CE640 tDesc;
    int nDimension;
    pResource->GetType(&nDimension);
    unsigned int nBindFlags = 0;
    switch (nDimension)
    {
    case 2:
    {
        D3D11_TEXTURE1D_DESC tTexture;
        ((ID3D11Texture1D_1409CE640*)pResource)->GetDesc(&tTexture);
        nBindFlags = tTexture.BindFlags;
        tDesc.nType = 0;
        tDesc.nFormat = sub_00000001409C7A20(tTexture.Format);
        tDesc.nWidth = tTexture.Width;
        tDesc.nHeight = 1;
        tDesc.nDepth = 1;
        tDesc.nArraySize = tTexture.ArraySize;
        tDesc.nMips = tTexture.MipLevels;
        tDesc.nSamples = 0;
        break;
    }
    case 3:
    {
        D3D11_TEXTURE2D_DESC tTexture;
        ((ID3D11Texture2D_1409CE640*)pResource)->GetDesc(&tTexture);
        nBindFlags = tTexture.BindFlags;
        tDesc.nType = 2;
        tDesc.nFormat = sub_00000001409C7A20(tTexture.Format);
        tDesc.nWidth = tTexture.Width;
        tDesc.nHeight = tTexture.Height;
        tDesc.nDepth = 1;
        tDesc.nArraySize = tTexture.ArraySize;
        tDesc.nMips = tTexture.MipLevels;
        tDesc.nSamples = ToSampleCount_1409CE640(tTexture.SampleDesc.Count);
        break;
    }
    case 4:
    {
        D3D11_TEXTURE3D_DESC tTexture;
        ((ID3D11Texture3D_1409CE640*)pResource)->GetDesc(&tTexture);
        nBindFlags = tTexture.BindFlags;
        tDesc.nType = 8;
        tDesc.nFormat = sub_00000001409C7A20(tTexture.Format);
        tDesc.nWidth = tTexture.Width;
        tDesc.nHeight = tTexture.Height;
        tDesc.nDepth = tTexture.Depth;
        tDesc.nArraySize = 1;
        tDesc.nMips = tTexture.MipLevels;
        tDesc.nSamples = 0;
        break;
    }
    default:
        return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTexture", Error_1409D5910(1), "Unsupported shared resource: %u", nDimension);
    }
    tDesc.nUsage = 8 | 16;
    if (nBindFlags & 0x80)
        tDesc.nUsage |= 2;
    if (nBindFlags & 0x60)
        tDesc.nUsage |= 4;
    if (nBindFlags & 8)
        tDesc.nUsage |= 1;
    sub_00000001409ABC60(&pTexture->tDesc, &tDesc);
    *ppTexture = pTexture;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
