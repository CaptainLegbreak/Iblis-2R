struct ID3D12Device_1409B7830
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
    virtual long CheckFeatureSupport(int nFeature, void* pData, unsigned int nSize);   // 0x68
};

extern const unsigned int g_000000014158EB30[256];   // 0x000000014158EB30
extern const unsigned int g_0000000141590210[256];   // 0x0000000141590210

struct D3D12_FEATURE_DATA_FORMAT_SUPPORT_1409B7830
{
    int Format;                             // 0x00
    unsigned int Support1;                  // 0x04
    unsigned int Support2;                  // 0x08
};
struct D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS_1409B7830
{
    int Format;                             // 0x00
    unsigned int SampleCount;               // 0x04
    int Flags;                              // 0x08
    unsigned int NumQualityLevels;          // 0x0C
};

// The format of a view of a texture. The depth formats have one for each of the texture's planes.
inline int GetViewFormat_1409B7830(unsigned char nFormat, unsigned char nPlane)
{
    switch (nFormat)
    {
    case 0x83:
        return 0x38;
    case 0x84:
        return 0x29;
    case 0x85:
        return 0x2E;
    case 0x86:
        if (nPlane == 0)
            return 0x2E;
        if (nPlane == 1)
            return 0x2F;
        break;
    case 0x87:
        if (nPlane == 0)
            return 0x15;
        if (nPlane == 1)
            return 0x16;
        break;
    }
    return (int)g_000000014158EB30[nFormat];
}
inline void AddFlag_1409B7830(unsigned int& nFlags, unsigned int nFlag)
{
    nFlags |= nFlag;
}

struct Device_1409B7830
{
    char aUnknown00[0x68];
    ID3D12Device_1409B7830* pDevice;              // 0x68

    unsigned int GetFormatCaps(unsigned char nFormat, unsigned char nSamples);
};

// pm_dx12::Device::GetFormatCaps: what the card can do with a format.
// 0x00000001409B7830
unsigned int Device_1409B7830::GetFormatCaps(unsigned char nFormat, unsigned char nSamples)
{
    unsigned int nCaps = 0;
    const int nDxgi = (int)g_000000014158EB30[nFormat];
    if (nDxgi == 0)
        return nCaps;
    const unsigned int nTraits = g_0000000141590210[nFormat];
    unsigned int nSupport1 = 0;
    unsigned int nSupport2 = 0;
    {
        D3D12_FEATURE_DATA_FORMAT_SUPPORT_1409B7830 tSupport = {};
        tSupport.Format = nDxgi;
        if (pDevice->CheckFeatureSupport(3, &tSupport, sizeof(tSupport)) >= 0)
        {
            nSupport1 = tSupport.Support1;
            nSupport2 = tSupport.Support2;
        }
    }
    unsigned int nViewSupport1 = nSupport1;
    if (nTraits & 0x20)
    {
        D3D12_FEATURE_DATA_FORMAT_SUPPORT_1409B7830 tView = {};
        tView.Format = GetViewFormat_1409B7830(nFormat, 0);
        if (pDevice->CheckFeatureSupport(3, &tView, sizeof(tView)) >= 0)
            nViewSupport1 = tView.Support1;
    }
    if (nSupport1 & 0x2)
        AddFlag_1409B7830(nCaps, 0x1);
    if (nSupport1 & 0x2)
        AddFlag_1409B7830(nCaps, 0x2);
    if (nSupport1 & 0x10)
        AddFlag_1409B7830(nCaps, 0x4);
    if (nSupport1 & 0x20)
        AddFlag_1409B7830(nCaps, 0x8);
    if (nSupport1 & 0x40)
        AddFlag_1409B7830(nCaps, 0x10);
    if (nSupport1 & 0x80)
        AddFlag_1409B7830(nCaps, 0x20);
    if (nSupport1 & 0x80)
        AddFlag_1409B7830(nCaps, 0x40);
    if (nViewSupport1 & 0x100)
        AddFlag_1409B7830(nCaps, 0x80);
    if (nSupport1 & 0x2000000)
        AddFlag_1409B7830(nCaps, 0x100);
    if (nSupport1 & 0x4000)
        AddFlag_1409B7830(nCaps, 0x400);
    if (nSupport1 & 0x10000)
        AddFlag_1409B7830(nCaps, 0x800);
    AddFlag_1409B7830(nCaps, 0x1000);
    AddFlag_1409B7830(nCaps, 0x2000);
    if (nSupport1 & 0x8000)
        AddFlag_1409B7830(nCaps, 0x4000);
    if (nViewSupport1 & 0x40000)
        AddFlag_1409B7830(nCaps, 0x10000);
    if (nViewSupport1 & 0x200)
        AddFlag_1409B7830(nCaps, 0x20000);
    if (nViewSupport1 & 0x400)
        AddFlag_1409B7830(nCaps, 0x40000);
    if (nSupport2 & 0x80)
        AddFlag_1409B7830(nCaps, 0x80000);
    const unsigned int nAtomics = 0x1 | 0x2 | 0x4 | 0x8 | 0x10 | 0x20;
    if ((nSupport2 & nAtomics) == nAtomics)
        AddFlag_1409B7830(nCaps, 0x100000);
    if (nSamples != 0)
    {
        D3D12_FEATURE_DATA_MULTISAMPLE_QUALITY_LEVELS_1409B7830 tLevels = {};
        tLevels.Format = nDxgi;
        tLevels.SampleCount = 1 << nSamples;
        tLevels.Flags = 0;
        tLevels.NumQualityLevels = 0;
        if (pDevice->CheckFeatureSupport(4, &tLevels, sizeof(tLevels)) >= 0 && tLevels.NumQualityLevels > 0)
            AddFlag_1409B7830(nCaps, 0x8000);
    }
    return nCaps;
}
