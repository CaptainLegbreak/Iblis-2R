#include <cstring>
// pm_dx11::Device::CreateSampler: fills a D3D11_SAMPLER_DESC from the game's sampler description and makes the state.
struct D3D11_SAMPLER_DESC_140A40C60
{
    int Filter;                         // 0x00
    int AddressU;                       // 0x04
    int AddressV;                       // 0x08
    int AddressW;                       // 0x0C
    float MipLODBias;                   // 0x10
    unsigned int MaxAnisotropy;         // 0x14
    int ComparisonFunc;                 // 0x18
    float BorderColor[4];               // 0x1C
    float MinLOD;                       // 0x2C
    float MaxLOD;                       // 0x30
};
struct ID3D11SamplerState_140A40C60;

struct ID3D11Device_140A40C60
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
    virtual long CreateSamplerState(const D3D11_SAMPLER_DESC_140A40C60* pDesc, ID3D11SamplerState_140A40C60** ppState);   // 0xB8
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

struct SamplerDesc_140A40C60
{
    unsigned char nMinFilter;           // 0x00
    unsigned char nMagFilter;           // 0x01
    unsigned char nMipFilter;           // 0x02
    unsigned char nReduction;           // 0x03
    unsigned char nAddressU;            // 0x04
    unsigned char nAddressV;            // 0x05
    unsigned char nAddressW;            // 0x06
    unsigned int nMaxAnisotropy;        // 0x08
    unsigned char nCompare;             // 0x0C
    unsigned char nBorder;              // 0x0D
    float fMinLod;                      // 0x10
    float fMaxLod;                      // 0x14
    float fMipBias;                     // 0x18
};

struct Error_140A40C60
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A40C60() {}
    explicit operator bool() const { return nCode != 0; }
    explicit Error_140A40C60(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_140A40C60(Error_140A40C60* pError, long hResult)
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
inline Error_140A40C60 MakeError_140A40C60(long hResult)
{
    Error_140A40C60 tError;
    SetError_140A40C60(&tError, hResult);
    return tError;
}

struct Border_140A40C60
{
    float aColor[4];
};
extern const int g_0000000141670F08[4];                 // 0x0000000141670F08
extern const int g_0000000141670F18[4];                 // 0x0000000141670F18
extern const int g_0000000141670ED0[6];                 // 0x0000000141670ED0
extern const int g_0000000141670DD0[8];                 // 0x0000000141670DD0
extern const Border_140A40C60 g_0000000141670E40[3];    // 0x0000000141670E40

extern long volatile g_0000000141D0B0CC;   // 0x0000000141D0B0CC
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_140A40C60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct ISamplerState_140A40C60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Sampler_140A40C60
{
    int nId;                                        // 0x00
    ID3D11SamplerState_140A40C60* pState;           // 0x08
};

struct Device_140A40C60
{
    char unk000[0x10];
    IAllocator_140A40C60* pAllocator;   // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_140A40C60* pDevice;    // 0x058

    Error_140A40C60 CreateSampler(const SamplerDesc_140A40C60& rDesc, ID3D11SamplerState_140A40C60** ppState);   // 0x0000000140A48600
    void Destroy(Sampler_140A40C60* pSampler)
    {
        if (pSampler)
        {
            if (pSampler->pState)
            {
                ((ISamplerState_140A40C60*)pSampler->pState)->Release();
                pSampler->pState = 0;
            }
            pAllocator->Free(pSampler);
        }
    }
    Error_140A40C60 MakeSampler(const SamplerDesc_140A40C60& rDesc, Sampler_140A40C60** ppSampler);
};

struct SamplerHolder_140A40C60
{
    Device_140A40C60* pOwner;
    Sampler_140A40C60* pSampler;

    SamplerHolder_140A40C60(Device_140A40C60* pDevice, Sampler_140A40C60* p) : pOwner(pDevice), pSampler(p) {}
    ~SamplerHolder_140A40C60() { pOwner->Destroy(pSampler); }
    Sampler_140A40C60* Release() { Sampler_140A40C60* p = pSampler; pSampler = 0; return p; }
};

// Allocates a sampler record with the next id, creates its D3D11 sampler state, and hands the record back; on
// failure releases the state, frees the record and returns the error.
// 0x0000000140A40C60
Error_140A40C60 Device_140A40C60::MakeSampler(const SamplerDesc_140A40C60& rDesc, Sampler_140A40C60** ppSampler)
{
    Sampler_140A40C60* pNew = (Sampler_140A40C60*)pAllocator->Allocate(0x10, 8);
    memset(pNew, 0, sizeof(*pNew));
    pNew->nId = _InterlockedExchangeAdd(&g_0000000141D0B0CC, 1) + 1;
    SamplerHolder_140A40C60 tHolder(this, pNew);
    Error_140A40C60 tError = CreateSampler(rDesc, &tHolder.pSampler->pState);
    if (tError.nCode)
        return tError;
    *ppSampler = tHolder.Release();
    return Error_140A40C60(0);
}
