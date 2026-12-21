struct ResourceDesc_140A20740;
// The D3D12 resource description as the game lays it out.
struct ResourceDesc_140A20740
{
    unsigned int Dimension;                 // 0x00
    unsigned long long Alignment;           // 0x08
    unsigned long long Width;               // 0x10
    unsigned int Height;                    // 0x18
    unsigned short DepthOrArraySize;        // 0x1C
    unsigned short MipLevels;               // 0x1E
    unsigned int Format;                    // 0x20
    unsigned int SampleCount;               // 0x24
    unsigned int SampleQuality;             // 0x28
    unsigned int Layout;                    // 0x2C
    unsigned int Flags;                     // 0x30
};

struct Extra_140A20740
{
    unsigned char nFirst;                   // 0x00
    unsigned char nLayout;                  // 0x01
    unsigned char aRest[7];                 // 0x02
};

struct TextureInfo_140A20740
{
    unsigned char nType;                    // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned char nFormat;                  // 0x08
    Extra_140A20740 tExtra;                 // 0x09
    unsigned int nWidth;                    // 0x14
    unsigned int nHeight;                   // 0x18
    unsigned short nDepth;                  // 0x1C
    char pad1E[2];
    unsigned short nArraySize;              // 0x20
    char pad22[2];
    unsigned short nMipLevels;              // 0x24
    char pad26[2];
    unsigned char nSamplesLog2;             // 0x28
    char pad29[0x13];
    bool bTypedFormat;                      // 0x3C
};

struct Result_140A20740
{
    short nCode;                            // 0x00
    int nValue;                             // 0x04

    Result_140A20740() : nCode(0), nValue(0) {}
};

Result_140A20740 sub_0000000140A20740(ResourceDesc_140A20740* pDesc, Extra_140A20740* pExtra, const TextureInfo_140A20740* pInfo);   // 0x0000000140A20740

// D3D12_RESOURCE_ALLOCATION_INFO.
struct AllocationInfo_140A2A700
{
    unsigned long long SizeInBytes;         // 0x00
    unsigned long long Alignment;           // 0x08
};

// The ID3D12Device slots up to GetResourceAllocationInfo.
struct ID3D12Device_140A2A700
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
    virtual AllocationInfo_140A2A700 GetResourceAllocationInfo(unsigned int visibleMask, unsigned int numResourceDescs, const ResourceDesc_140A20740* pResourceDescs);
};

// A texture's size and the heap alignment it needs.
struct TextureSize_140A2A700
{
    unsigned long long nSize;               // 0x00
    unsigned int nAlignment;                // 0x08
};

struct Renderer_140A2A700
{
    char pad00[0x68];
    ID3D12Device_140A2A700* pDevice;        // 0x68

    TextureSize_140A2A700 GetTextureSize(const TextureInfo_140A20740* pInfo);
};

// Asks the device how much memory a texture needs: 64 KB alignment, or 4 MB when the reported alignment is larger
// (multisampled); zero when the description is invalid.
// 0x0000000140A2A700
TextureSize_140A2A700 Renderer_140A2A700::GetTextureSize(const TextureInfo_140A20740* pInfo)
{
    ResourceDesc_140A20740 tDesc;
    Extra_140A20740 tExtra;
    TextureSize_140A2A700 tSize;
    Result_140A20740 tResult = sub_0000000140A20740(&tDesc, &tExtra, pInfo);
    if ((char)tResult.nCode)
    {
        TextureSize_140A2A700 tEmpty = {};
        return tEmpty;
    }
    AllocationInfo_140A2A700 tInfo = pDevice->GetResourceAllocationInfo(0, 1, &tDesc);
    tSize.nSize = tInfo.SizeInBytes;
    tSize.nAlignment = tInfo.Alignment <= 0x10000 ? 0x10000 : 0x400000;
    return tSize;
}
