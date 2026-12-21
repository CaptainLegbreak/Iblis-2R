// pm_dx11::Device::CreateSampler: fills a D3D11_SAMPLER_DESC from the game's sampler description and makes the state.
struct D3D11_SAMPLER_DESC_140A48600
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
struct ID3D11SamplerState_140A48600;

struct ID3D11Device_140A48600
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
    virtual long CreateSamplerState(const D3D11_SAMPLER_DESC_140A48600* pDesc, ID3D11SamplerState_140A48600** ppState);   // 0xB8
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

struct SamplerDesc_140A48600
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

struct Error_140A48600
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A48600() {}
    explicit Error_140A48600(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_140A48600(Error_140A48600* pError, long hResult)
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
inline Error_140A48600 MakeError_140A48600(long hResult)
{
    Error_140A48600 tError;
    SetError_140A48600(&tError, hResult);
    return tError;
}

struct Border_140A48600
{
    float aColor[4];
};
extern const int g_0000000141670F08[4];                 // 0x0000000141670F08
extern const int g_0000000141670F18[4];                 // 0x0000000141670F18
extern const int g_0000000141670ED0[6];                 // 0x0000000141670ED0
extern const int g_0000000141670DD0[8];                 // 0x0000000141670DD0
extern const Border_140A48600 g_0000000141670E40[3];    // 0x0000000141670E40

struct Device_140A48600
{
    char unk000[0x58];
    ID3D11Device_140A48600* pDevice;    // 0x058
    char unk060[0x278 - 0x60];
    int nFeatureLevel;                  // 0x278

    Error_140A48600 Report(const char* szFunction, long hResult, const char* szWhat)
    {
        return sub_0000000140A15620(2, szFunction, MakeError_140A48600(hResult), szWhat);
    }
    Error_140A48600 CreateSampler(const SamplerDesc_140A48600& rDesc, ID3D11SamplerState_140A48600** ppState);
    Error_140A48600 sub_0000000140A15620(int nSeverity, const char* szFunction, Error_140A48600 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// 0x0000000140A48600
Error_140A48600 Device_140A48600::CreateSampler(const SamplerDesc_140A48600& rDesc, ID3D11SamplerState_140A48600** ppState)
{
    int nFilter = g_0000000141670F08[rDesc.nReduction] & 3;
    if (rDesc.nMaxAnisotropy > 1)
        nFilter = (nFilter << 7) | 0x55;
    else
        nFilter = (((((nFilter << 3) | (g_0000000141670F18[rDesc.nMinFilter] & 3)) << 2) | (g_0000000141670F18[rDesc.nMagFilter] & 3)) << 2) | (g_0000000141670F18[rDesc.nMipFilter] & 3);
    D3D11_SAMPLER_DESC_140A48600 tDesc;
    tDesc.Filter = nFilter;
    tDesc.AddressU = g_0000000141670ED0[rDesc.nAddressU];
    tDesc.AddressV = g_0000000141670ED0[rDesc.nAddressV];
    tDesc.AddressW = g_0000000141670ED0[rDesc.nAddressW];
    tDesc.MipLODBias = rDesc.fMipBias;
    tDesc.MaxAnisotropy = rDesc.nMaxAnisotropy;
    tDesc.ComparisonFunc = g_0000000141670DD0[rDesc.nCompare];
    *(Border_140A48600*)tDesc.BorderColor = g_0000000141670E40[rDesc.nBorder];
    tDesc.MinLOD = rDesc.fMinLod;
    tDesc.MaxLOD = nFeatureLevel < 0xA000 ? 3.402823466e+38f : rDesc.fMaxLod;
    long hResult = pDevice->CreateSamplerState(&tDesc, ppState);
    if (hResult < 0)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return sub_0000000140A15620(2, "pm_dx11::Device::CreateSampler", MakeError_140A48600(hResult), "CreateSamplerState Failed");
    }
    return Error_140A48600(0);
}
