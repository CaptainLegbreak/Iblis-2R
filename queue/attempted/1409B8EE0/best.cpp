struct Allocator_1409B17F0;
struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BA920() {}
    ErrorInfo_00000001409BA920(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

extern const unsigned int g_0000000141590210[];   // 0x0000000141590210
extern const unsigned int g_000000014158EB30[];   // 0x000000014158EB30
extern const char g_0000000141679800[];   // 0x0000000141679800 (IID_ID3D12Resource)

// The units this one calls, spelled as their definitions spell them
struct Packed_A1E870;
struct Input_A1E870;
void sub_00000001409ABC60(Packed_A1E870* out, const Input_A1E870* in);   // 0x00000001409ABC60

struct ResourceDesc_1409ADB30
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
struct Extra_1409ADB30
{
    unsigned char nFirst;                   // 0x00
    unsigned char nLayout;                  // 0x01
    unsigned char aRest[7];                 // 0x02
};
struct Float4_A2BAF0
{
    float x, y, z, w;
};
struct TextureInfo_1409ADB30
{
    unsigned char nType;                    // 0x00
    unsigned int nFlags;                    // 0x04 (4: has a clear value)
    unsigned char nFormat;                  // 0x08
    Extra_1409ADB30 tExtra;                 // 0x09
    unsigned int nWidth;                    // 0x14
    unsigned int nHeight;                   // 0x18
    unsigned short nDepth;                  // 0x1C
    char pad1E[2];
    unsigned short nArraySize;              // 0x20
    char pad22[2];
    unsigned short nMipLevels;              // 0x24
    char pad26[2];
    unsigned char nSamplesLog2;             // 0x28
    char pad29[3];
    union
    {
        Float4_A2BAF0 tClearColor;          // 0x2C
        struct
        {
            float fClearDepth;              // 0x2C
            unsigned char nClearStencil;    // 0x30
        };
    };
};
struct Result_1409ADB30
{
    short nCode;                            // 0x00
    int nValue;                             // 0x04

    Result_1409ADB30() : nCode(0), nValue(0) {}
};
ErrorInfo_00000001409BA920 sub_00000001409ADB30(ResourceDesc_1409ADB30* pDesc, Extra_1409ADB30* pExtra, const TextureInfo_1409ADB30* pInfo);   // 0x00000001409ADB30
// iblis: differs the same 8-byte status, spelled as this unit spells the device's results

// Returns the flag bit for the given usage; usage 9 picks 0x10 or 4 from the kind's table flags, and unknown usages give 0.
// The verified body, kept here so the compiler knows which registers it leaves alone (MATCHING_LESSONS).
// 0x00000001409AD8D0
static __declspec(noinline) unsigned int sub_00000001409AD8D0(unsigned char nKind, unsigned char nUsage)
{
    switch (nUsage)
    {
    case 0:
        return 0;
    case 1:
        return 0x80;
    case 2:
        return 0xA0;
    case 3:
        return 0x40;
    case 4:
        return 0x60;
    case 5:
        return 0xC0;
    case 6:
        return 0xE0;
    case 8:
        return 8;
    case 7:
        return 0x20;
    case 9:
        return (g_0000000141590210[nKind] & 0x20) ? 0x10 : 4;
    case 11:
        return 0x400;
    case 12:
        return 0x800;
    case 13:
        return 0x1000;
    case 14:
        return 0x2000;
    }
    return 0;
}

struct Owner_A1F280;
struct Item_A1F280;
void sub_00000001409AC670(Owner_A1F280* owner, Item_A1F280* item);   // 0x00000001409AC670

// D3D12 (d3d12.h)
struct D3D12_HEAP_PROPERTIES_A2BAF0
{
    unsigned int Type;                      // 0x00
    unsigned int CPUPageProperty;           // 0x04
    unsigned int MemoryPoolPreference;      // 0x08
    unsigned int CreationNodeMask;          // 0x0C
    unsigned int VisibleNodeMask;           // 0x10
};
struct D3D12_DEPTH_STENCIL_VALUE_A2BAF0
{
    float Depth;
    unsigned char Stencil;
};
struct D3D12_CLEAR_VALUE_A2BAF0
{
    unsigned int Format;
    union
    {
        float Color[4];
        Float4_A2BAF0 tColor;
        D3D12_DEPTH_STENCIL_VALUE_A2BAF0 DepthStencil;
    };
};
struct D3D12_RESOURCE_ALLOCATION_INFO_A2BAF0
{
    unsigned long long SizeInBytes;
    unsigned long long Alignment;
};

struct ID3D12Device_A2BAF0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24();
    virtual D3D12_RESOURCE_ALLOCATION_INFO_A2BAF0 GetResourceAllocationInfo(unsigned int visibleMask, unsigned int numResourceDescs,
                                                                           const ResourceDesc_1409ADB30* pResourceDescs);   // slot 25
    virtual void Slot26();
    virtual int CreateCommittedResource(const D3D12_HEAP_PROPERTIES_A2BAF0* pHeapProperties, unsigned int HeapFlags,
                                        const ResourceDesc_1409ADB30* pDesc, unsigned int InitialResourceState,
                                        const D3D12_CLEAR_VALUE_A2BAF0* pOptimizedClearValue, const void* riidResource,
                                        void** ppvResource);   // slot 27
};

// The texture record this fills in
struct Texture_A2BAF0
{
    char pad00[0x08];
    void* pResource;                        // 0x08
    char tPacked[0x0C];                     // 0x10 (0x1409ABC60's packed description)
    unsigned char nLayout;                  // 0x1C
    char pad1D[0x20 - 0x1D];
    unsigned int nKind;                     // 0x20 (the memory record handed to 0x1409AC670 starts here)
    char pad24[0x28 - 0x24];
    void* pHandle;                          // 0x28
    unsigned long long nSize;               // 0x30
    unsigned long long nUnknown38;          // 0x38
    char pad40[0x60 - 0x40];
    unsigned int* pMemory;                  // 0x60
};

struct Device_00000001409BA920
{
    char pad00[0x10];
    Allocator_1409B17F0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_A2BAF0* pDevice;               // 0x68
    char pad70[0xA8 - 0x70];
    void* pUnknownA8;                           // 0xA8 (when set, heaps are created with flag 0x1000)
    char padB0[0x2D0 - 0xB0];
    char tMemory[1];                            // 0x2D0 (0x1409AC670's owner)

    ErrorInfo_00000001409BA920 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    ErrorInfo_00000001409BA920 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BA920 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BA920 InitTexture(const TextureInfo_1409ADB30* pInfo, bool bUsage, Texture_A2BAF0* pTexture, bool bTrackMemory);
};

// pm_dx12::Device::InitTexture
// 0x00000001409B8EE0
ErrorInfo_00000001409BA920 Device_00000001409BA920::InitTexture(const TextureInfo_1409ADB30* pInfo, bool bUsage, Texture_A2BAF0* pTexture, bool bTrackMemory)
{
    sub_00000001409ABC60(reinterpret_cast<Packed_A1E870*>(pTexture->tPacked), reinterpret_cast<const Input_A1E870*>(pInfo));

    ResourceDesc_1409ADB30 tDesc;
    {
        Extra_1409ADB30 tExtra;
        tExtra.nLayout = 0;
        ErrorInfo_00000001409BA920 tResult = sub_00000001409ADB30(&tDesc, &tExtra, pInfo);
        if (tResult.nKind)
            return tResult;
        pTexture->nLayout = tExtra.nLayout;
    }

    D3D12_HEAP_PROPERTIES_A2BAF0 tHeap;
    tHeap.Type = 1;
    tHeap.CPUPageProperty = 0;
    tHeap.MemoryPoolPreference = 0;
    tHeap.CreationNodeMask = 1;
    tHeap.VisibleNodeMask = 1;
    const unsigned int nHeapFlags = pUnknownA8 ? 0x1000 : 0;
    const unsigned int nState = sub_00000001409AD8D0(pInfo->nFormat, bUsage);

    D3D12_CLEAR_VALUE_A2BAF0 tClear;
    D3D12_CLEAR_VALUE_A2BAF0* pClear = nullptr;
    if (pInfo->nFlags & 4)
    {
        pClear = &tClear;
        tClear.Format = g_000000014158EB30[pInfo->nFormat];
        if (g_0000000141590210[pInfo->nFormat] & 0x20)
        {
            tClear.DepthStencil.Depth = pInfo->fClearDepth;
            tClear.DepthStencil.Stencil = pInfo->nClearStencil;
        }
        else
        {
            tClear.tColor = pInfo->tClearColor;
        }
    }

    const int hResult = pDevice->CreateCommittedResource(&tHeap, nHeapFlags, &tDesc, nState, pClear, g_0000000141679800, &pTexture->pResource);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx12::Device::InitTexture", sub_00000001409AF6D0(hResult), "CreateCommittedResource Failed");
    if (bTrackMemory)
    {
        pTexture->pHandle = pTexture->pResource;
        pTexture->nSize = pDevice->GetResourceAllocationInfo(0, 1, &tDesc).SizeInBytes;
        pTexture->nUnknown38 = 0;
        sub_00000001409AC670(reinterpret_cast<Owner_A1F280*>(tMemory), reinterpret_cast<Item_A1F280*>(&pTexture->nKind));
        pTexture->pMemory = &pTexture->nKind;
    }
    return ErrorInfo_00000001409BA920(0, 0, 0);
}
