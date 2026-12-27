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

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

inline long NextId_1409CF020()
{
    const long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11Resource_1409CF020;
struct IObject_00000001409D6550 : IUnknown_1409CB600
{
};

// D3D11_SHADER_RESOURCE_VIEW_DESC
struct TEX_MIP_1409CF020 { unsigned int MostDetailedMip; unsigned int MipLevels; };
struct TEX_MIP_ARRAY_1409CF020 { unsigned int MostDetailedMip; unsigned int MipLevels; unsigned int FirstArraySlice; unsigned int ArraySize; };
struct TEX2DMS_ARRAY_1409CF020 { unsigned int FirstArraySlice; unsigned int ArraySize; };
struct TEXCUBE_ARRAY_1409CF020 { unsigned int MostDetailedMip; unsigned int MipLevels; unsigned int First2DArrayFace; unsigned int NumCubes; };
struct D3D11_SHADER_RESOURCE_VIEW_DESC_1409CF020
{
    int Format;                         // 0x00
    int ViewDimension;                  // 0x04
    union                               // 0x08
    {
        TEX_MIP_1409CF020 Texture1D;
        TEX_MIP_ARRAY_1409CF020 Texture1DArray;
        TEX_MIP_1409CF020 Texture2D;
        TEX_MIP_ARRAY_1409CF020 Texture2DArray;
        TEX2DMS_ARRAY_1409CF020 Texture2DMSArray;
        TEX_MIP_1409CF020 Texture3D;
        TEX_MIP_1409CF020 TextureCube;
        TEXCUBE_ARRAY_1409CF020 TextureCubeArray;
    };
};

struct ID3D11Device_1409CF020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual long CreateShaderResourceView(ID3D11Resource_1409CF020* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC_1409CF020* pDesc, IObject_00000001409D6550** ppView);   // 0x38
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

// A view and the identity of the resource behind it, as 0x1409D6550 fills it
struct Key_00000001409D6550
{
    IObject_00000001409D6550* pObject;  // 0x00
    unsigned int nHash;                 // 0x08
    unsigned int nPacked;               // 0x0C
};
void sub_00000001409D6550(Key_00000001409D6550* pThis, IObject_00000001409D6550* pObject, int nX, int nWidth, int nY, int nHeight);   // 0x00000001409D6550

// A texture's description in two words
struct PackedTextureDesc_1409CF020
{
    unsigned int n00;                   // 0x00
    unsigned int nType : 4;             // 0x04
    unsigned int nFormat : 8;
    unsigned int nDepthMinusOne : 11;
    unsigned int nMipsMinusOne : 4;

    unsigned char GetType() const { return (unsigned char)nType; }
    unsigned char GetFormat() const { return (unsigned char)nFormat; }
    unsigned int GetMipCount() const { return nMipsMinusOne + 1; }
    unsigned int GetArraySize() const { return GetType() == 8 ? 1 : nDepthMinusOne + 1; }
};
struct Texture_1409CF020
{
    long nId;                           // 0x00
    ID3D11Resource_1409CF020* pResource;      // 0x08
    PackedTextureDesc_1409CF020 tDesc;        // 0x10
};

struct ViewRange_1409CF020
{
    unsigned int nFirst;                // 0x00
    unsigned int nCount;                // 0x04 (0 is the rest)
};

// What the caller asks for; what it leaves open comes from the texture
struct TextureViewDesc_1409CF020
{
    Texture_1409CF020* pTexture;              // 0x00
    unsigned char nType;                // 0x08 (1D, 1D array, 2D, 2D array, 2DMS, 2DMS array, cube, cube array, 3D; 9 is open)
    unsigned char nFormat;              // 0x09 (0x88 is open)
    ViewRange_1409CF020 tMips;            // 0x0C
    ViewRange_1409CF020 tSlices;          // 0x14
    unsigned char n1C;                  // 0x1C
    unsigned char nPlane;               // 0x1D
};

inline unsigned int SliceCount_1409CF020(unsigned char nType, unsigned int nCount)
{
    switch (nType)
    {
    case 6:
    case 7:
        return nCount * 6;
    }
    return nCount;
}
inline void Resolve_1409CF020(TextureViewDesc_1409CF020* pView, const PackedTextureDesc_1409CF020* pTexture)
{
    const unsigned char nType = pTexture ? pTexture->GetType() : (unsigned char)9;
    if (pView->nType == 9)
        pView->nType = nType;
    if (pView->nFormat == 0x88 && pTexture)
        pView->nFormat = pTexture->GetFormat();
    if (pView->tMips.nCount == 0)
        pView->tMips.nCount = pTexture ? pTexture->GetMipCount() - pView->tMips.nFirst : 1;
    if (pView->tSlices.nCount == 0)
    {
        pView->tSlices.nCount = SliceCount_1409CF020(nType, pTexture ? pTexture->GetArraySize() : 1);
        pView->tSlices.nCount -= pView->tSlices.nFirst;
    }
}

struct TextureView_1409CF020
{
    long nId = NextId_1409CF020();   // 0x00
    Key_00000001409D6550 tView;         // 0x08

    TextureView_1409CF020() = default;
};

struct Device_1409CF020
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CF020* pDevice;    // 0x058

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    void DestroyView(TextureView_1409CF020* pView)
    {
        if (pView)
        {
            if (pView->tView.pObject)
            {
                pView->tView.pObject->Release();
                pView->tView.pObject = nullptr;
            }
            pAllocator->Free(pView);
        }
    }
    Error_1409D5910 CreateTextureView(const TextureViewDesc_1409CF020* pDesc, TextureView_1409CF020** ppView);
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

extern const int g_000000014158F410[256];   // 0x000000014158F410

// Maps a code to its value, with a few codes that depend on the variant; the rest come from the table.
// 0x00000001409C79B0
static __declspec(noinline) int sub_00000001409C79B0(unsigned char nCode, unsigned char nVariant)
{
    switch (nCode)
    {
    case 0x83:
        return 0x38;
    case 0x84:
        return 0x29;
    case 0x85:
        return 0x2E;
    case 0x86:
        if (nVariant == 0)
        {
            return 0x2E;
        }
        if (nVariant == 1)
        {
            return 0x2F;
        }
        break;
    case 0x87:
        if (nVariant == 0)
        {
            return 0x15;
        }
        if (nVariant == 1)
        {
            return 0x16;
        }
        break;
    }
    return g_000000014158F410[nCode];
}

// pm_dx11::Device::CreateTextureView: a view of a texture that shaders read; on failure it reports and destroys
// the view.
// 0x00000001409CF020
Error_1409D5910 Device_1409CF020::CreateTextureView(const TextureViewDesc_1409CF020* pDesc, TextureView_1409CF020** ppView)
{
    TextureViewDesc_1409CF020 tDesc = *pDesc;
    Texture_1409CF020* pTexture = tDesc.pTexture;
    Resolve_1409CF020(&tDesc, pTexture ? &pTexture->tDesc : nullptr);
    TextureView_1409CF020* pView = new (pAllocator->Allocate(sizeof(TextureView_1409CF020), 8)) TextureView_1409CF020();
    auto tClean = [&] { DestroyView(pView); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    ID3D11Resource_1409CF020* pResource = pTexture ? pTexture->pResource : nullptr;
    D3D11_SHADER_RESOURCE_VIEW_DESC_1409CF020 tViewDesc = {};
    tViewDesc.Format = sub_00000001409C79B0(tDesc.nFormat, tDesc.nPlane);
    switch (tDesc.nType)
    {
    case 0:
        tViewDesc.ViewDimension = 2;
        tViewDesc.Texture1D.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.Texture1D.MipLevels = tDesc.tMips.nCount;
        break;
    case 1:
        tViewDesc.ViewDimension = 3;
        tViewDesc.Texture1DArray.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.Texture1DArray.MipLevels = tDesc.tMips.nCount;
        tViewDesc.Texture1DArray.FirstArraySlice = tDesc.tSlices.nFirst;
        tViewDesc.Texture1DArray.ArraySize = tDesc.tSlices.nCount;
        break;
    case 2:
        tViewDesc.ViewDimension = 4;
        tViewDesc.Texture2D.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.Texture2D.MipLevels = tDesc.tMips.nCount;
        break;
    case 3:
        tViewDesc.ViewDimension = 5;
        tViewDesc.Texture2DArray.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.Texture2DArray.MipLevels = tDesc.tMips.nCount;
        tViewDesc.Texture2DArray.FirstArraySlice = tDesc.tSlices.nFirst;
        tViewDesc.Texture2DArray.ArraySize = tDesc.tSlices.nCount;
        break;
    case 4:
        tViewDesc.ViewDimension = 6;
        break;
    case 5:
        tViewDesc.ViewDimension = 7;
        tViewDesc.Texture2DMSArray.FirstArraySlice = tDesc.tSlices.nFirst;
        tViewDesc.Texture2DMSArray.ArraySize = tDesc.tSlices.nCount;
        break;
    case 6:
        tViewDesc.ViewDimension = 9;
        tViewDesc.TextureCube.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.TextureCube.MipLevels = tDesc.tMips.nCount;
        break;
    case 7:
        tViewDesc.ViewDimension = 10;
        tViewDesc.TextureCubeArray.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.TextureCubeArray.MipLevels = tDesc.tMips.nCount;
        tViewDesc.TextureCubeArray.First2DArrayFace = tDesc.tSlices.nFirst;
        tViewDesc.TextureCubeArray.NumCubes = tDesc.tSlices.nCount / 6;
        break;
    case 8:
        tViewDesc.ViewDimension = 8;
        tViewDesc.Texture3D.MostDetailedMip = tDesc.tMips.nFirst;
        tViewDesc.Texture3D.MipLevels = tDesc.tMips.nCount;
        break;
    }
    IObject_00000001409D6550* pResourceView = nullptr;
    if (pResource)
    {
        const long hResult = pDevice->CreateShaderResourceView(pResource, &tViewDesc, &pResourceView);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateTextureView", MakeResult(hResult), "CreateShaderResourceView Failed");
        }
    }
    sub_00000001409D6550(&pView->tView, pResourceView, tDesc.tMips.nFirst, tDesc.tMips.nCount, tDesc.tSlices.nFirst, tDesc.tSlices.nCount);
    *ppView = pView;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
