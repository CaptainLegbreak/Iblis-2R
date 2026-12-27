// Which plane of a depth-stencil format is read, in the format of a shader view.
extern const int g_000000014158F410[];   // 0x000000014158F410
extern const unsigned int g_0000000141590210[];   // 0x0000000141590210

inline int GetViewFormat_1409D01A0(unsigned char nFormat)
{
    switch (nFormat)
    {
    case 0x83:
        return 56;
    case 0x84:
        return 41;
    case 0x85:
    case 0x86:
        return 46;
    case 0x87:
        return 21;
    default:
        return g_000000014158F410[nFormat];
    }
}

struct D3D11_FEATURE_DATA_FORMAT_SUPPORT2_1409D01A0
{
    int InFormat;                       // 0x00
    unsigned int OutFormatSupport2;     // 0x04
};

struct ID3D11Device_1409D01A0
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
    virtual long CheckFormatSupport(int Format, unsigned int* pFormatSupport);   // 0xE8
    virtual long CheckMultisampleQualityLevels(int Format, unsigned int SampleCount, unsigned int* pNumQualityLevels);   // 0xF0
    virtual void Slot31();
    virtual void Slot32();
    virtual long CheckFeatureSupport(int Feature, void* pFeatureSupportData, unsigned int FeatureSupportDataSize);   // 0x108
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();   // 0x138
};

struct Device_1409D01A0
{
    char unk000[0x58];
    ID3D11Device_1409D01A0* pDevice;    // 0x058
    char unk060[0x278 - 0x60];
    int nFeatureLevel;                  // 0x278

    unsigned int GetFormatCaps(unsigned char nFormat, unsigned char nSampleCount);
};

inline void AddFlag_1409D01A0(unsigned int& nFlags, unsigned int nFlag)
{
    nFlags |= nFlag;
}

// What the device can do with a texture format: the driver's two support masks turned into the renderer's own bits.
// nSampleCount is the base 2 logarithm of the samples per pixel.
// 0x00000001409D01A0
unsigned int Device_1409D01A0::GetFormatCaps(unsigned char nFormat, unsigned char nSampleCount)
{
    unsigned int nCaps = 0;
    const int nDxgiFormat = g_000000014158F410[nFormat];
    if (!nDxgiFormat)
    {
        return nCaps;
    }
    const int nTypeFlags = g_0000000141590210[nFormat];
    unsigned int nSupport = 0;
    pDevice->CheckFormatSupport(nDxgiFormat, &nSupport);
    unsigned int nSupport2 = 0;
    D3D11_FEATURE_DATA_FORMAT_SUPPORT2_1409D01A0 tData = {};
    tData.InFormat = nDxgiFormat;
    if (pDevice->CheckFeatureSupport(3, &tData, sizeof(tData)) >= 0)
    {
        nSupport2 = tData.OutFormatSupport2;
    }
    unsigned int nViewSupport = nSupport;
    if (nTypeFlags & 0x20)
    {
        pDevice->CheckFormatSupport(GetViewFormat_1409D01A0(nFormat), &nViewSupport);
    }
    if (nSupport & 0x4)
        AddFlag_1409D01A0(nCaps, 0x1);
    if (nSupport & 0x2)
        AddFlag_1409D01A0(nCaps, 0x2);
    if (nSupport & 0x10)
        AddFlag_1409D01A0(nCaps, 0x4);
    if (nSupport & 0x20)
        AddFlag_1409D01A0(nCaps, 0x8);
    if (nSupport & 0x40)
        AddFlag_1409D01A0(nCaps, 0x10);
    if (nSupport & 0x80)
        AddFlag_1409D01A0(nCaps, 0x20);
    if (nSupport & 0x80 && nFeatureLevel >= 0xA100)
        AddFlag_1409D01A0(nCaps, 0x40);
    if (nViewSupport & 0x100)
        AddFlag_1409D01A0(nCaps, 0x80);
    if (nSupport & 0x2000000)
        AddFlag_1409D01A0(nCaps, 0x100);
    if (nSupport & 0x4000)
        AddFlag_1409D01A0(nCaps, 0x400);
    if (nSupport & 0x10000)
        AddFlag_1409D01A0(nCaps, 0x800);
    AddFlag_1409D01A0(nCaps, 0x1000);
    AddFlag_1409D01A0(nCaps, 0x2000);
    if (nSupport & 0x8000)
        AddFlag_1409D01A0(nCaps, 0x4000);
    if (nViewSupport & 0x40000)
        AddFlag_1409D01A0(nCaps, 0x10000);
    if (nViewSupport & 0x200)
        AddFlag_1409D01A0(nCaps, 0x20000);
    if (nViewSupport & 0x400)
        AddFlag_1409D01A0(nCaps, 0x40000);
    if (nSupport2 & 0x80)
        AddFlag_1409D01A0(nCaps, 0x80000);
    const unsigned int nAtomicOps = 0x3F;
    if ((nSupport2 & nAtomicOps) == nAtomicOps)
        AddFlag_1409D01A0(nCaps, 0x100000);
    if (nSampleCount)
    {
        nSupport = 0;
        if (pDevice->CheckMultisampleQualityLevels(nDxgiFormat, 1 << nSampleCount, &nSupport) >= 0 && nSupport > 0)
            AddFlag_1409D01A0(nCaps, 0x8000);
    }
    return nCaps;
}
