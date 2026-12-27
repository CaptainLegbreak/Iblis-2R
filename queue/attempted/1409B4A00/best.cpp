#include <d3d12.h>
#include <intrin.h>
#include <malloc.h>
#include <new>
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88
enum RangeKind_1409B4A00 : unsigned char
{
    RANGE_CONSTANT = 2
};
extern const RangeKind_1409B4A00 g_000000014158E948[];   // 0x000000014158E948
extern const D3D12_SHADER_VISIBILITY g_000000014158EA58[];   // 0x000000014158EA58
extern const D3D12_FILTER_REDUCTION_TYPE g_000000014158EA40[];   // 0x000000014158EA40
extern const D3D12_FILTER_TYPE g_000000014158EAE8[];   // 0x000000014158EAE8
extern const D3D12_TEXTURE_ADDRESS_MODE g_000000014158E9C8[];   // 0x000000014158E9C8
extern const D3D12_COMPARISON_FUNC g_000000014158E918[];   // 0x000000014158E918
extern const D3D12_STATIC_BORDER_COLOR g_000000014158EAD8[];   // 0x000000014158EAD8

// Lays several objects out in one block of memory: first their places, then the memory, then the objects.
struct Layout_1409B4A00
{
    IAllocator_415AEB00* pAllocator;
    unsigned long long nSize;
    char* pMemory;

    explicit Layout_1409B4A00(IAllocator_415AEB00* p) : pAllocator(p), nSize(0), pMemory(nullptr) {}
    template <class T> unsigned long long Add(unsigned long long nCount)
    {
        const unsigned long long nAt = (nSize + alignof(T) - 1) & ~(unsigned long long)(alignof(T) - 1);
        nSize = nAt + nCount * sizeof(T);
        return nAt;
    }
    void Allocate() { pMemory = (char*)pAllocator->Allocate(nSize, 16); }
    template <class T> T* Get(unsigned long long nAt)
    {
        return (T*)(pMemory + nAt);
    }
    // Starts the objects of an array at their place
    template <class T> T* Get(unsigned long long nAt, unsigned long long nCount)
    {
        T* p = (T*)(pMemory + nAt);
        for (unsigned long long i = 0; i < nCount; ++i)
            new (&p[i]) T;
        return p;
    }
};

// What the caller asks for
struct RangeDesc_1409B4A00
{
    unsigned char nType;                    // 0x00
    char unk01;
    unsigned char nVisibility;              // 0x02
    unsigned int nFirst;                    // 0x04
    unsigned int nSpace;                    // 0x08
    unsigned int nCount;                    // 0x0C
};
struct TableDesc_1409B4A00
{
    unsigned int nRanges;                   // 0x08
    const RangeDesc_1409B4A00* pRanges;           // 0x10
    unsigned int nFlags;                    // 0x18
};
struct BufferDesc_1409B4A00
{
    unsigned char nVisibility;              // 0x08
    unsigned int nRegister;                 // 0x0C
    unsigned int nSpace;                    // 0x10
    bool bVolatile;                         // 0x14
};
enum SlotType_1409B4A00 : unsigned char
{
    SLOT_TABLE = 0,
    SLOT_BUFFER = 1
};
struct SlotDesc_1409B4A00
{
    SlotType_1409B4A00 nType;                     // 0x00
    union
    {
        TableDesc_1409B4A00 tTable;               // 0x08
        BufferDesc_1409B4A00 tBuffer;             // 0x08
    };
};
struct SamplerDesc_1409B4A00
{
    unsigned char nMinFilter;               // 0x00
    unsigned char nMagFilter;               // 0x01
    unsigned char nMipFilter;               // 0x02
    unsigned char nReduction;               // 0x03
    unsigned char nAddressU;                // 0x04
    unsigned char nAddressV;                // 0x05
    unsigned char nAddressW;                // 0x06
    unsigned int nMaxAnisotropy;            // 0x08
    unsigned char nCompare;                 // 0x0C
    unsigned char nBorder;                  // 0x0D
    float fMinLod;                          // 0x10
    float fMaxLod;                          // 0x14
    float fLodBias;                         // 0x18
    char unk1C[8];
    unsigned char nVisibility;              // 0x24
    unsigned int nRegister;                 // 0x28
};
struct RootSignatureDesc_1409B4A00
{
    unsigned int nSlots;                    // 0x00
    const SlotDesc_1409B4A00* pSlots;             // 0x08
    unsigned int nSamplers;                 // 0x10
    const SamplerDesc_1409B4A00* pSamplers;       // 0x18
    unsigned int nFlags;                    // 0x20
};

// What the device keeps of it
struct Range_1409B4A00
{
    unsigned char nVisibility;              // 0x00
    RangeKind_1409B4A00 nKind;                    // 0x01
    unsigned int nFirst;                    // 0x04
    unsigned int nOffset;                   // 0x08
    unsigned int nCount;                    // 0x0C
};
struct Slot_1409B4A00
{
    Range_1409B4A00* pRanges = nullptr;           // 0x00
    unsigned int nRanges = 0;               // 0x08
    unsigned int nCount = 0;                // 0x0C
    unsigned int nOffset = 0;               // 0x10
    bool bStatic = false;                   // 0x14
};
struct RootSignature_1409B4A00
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ID3D12RootSignature* pRootSignature = nullptr;   // 0x08
    Slot_1409B4A00* pSlots = nullptr;             // 0x10
    unsigned int nSlots = 0;                // 0x18
};

struct Adapter_1409B4A00
{
    char unk00[0x80];
    unsigned int n80;                       // 0x80
};
enum BindingTier_1409B4A00 : unsigned char
{
    BINDING_TIER_1 = 1,
    BINDING_TIER_2 = 2
};
struct Device_1409B4A00
{
    char unk00[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x010
    char unk18[0x18];
    Adapter_1409B4A00* pAdapter;                  // 0x030
    char unk38[0x30];
    ID3D12Device* pDevice;                  // 0x068
    char unk70[0x188 - 0x70];
    int nVendor;                            // 0x188
    unsigned int nDriver;                   // 0x18C
    char unk190[0x289 - 0x190];
    BindingTier_1409B4A00 nBindingTier;           // 0x289

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    Error_1409D5910 CreateRootSignature(const RootSignatureDesc_1409B4A00* pDesc, RootSignature_1409B4A00** ppRootSignature);
    Error_1409D5910 sub_00000001409EB580(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pDesc, ID3D10Blob** ppBlob, ID3D10Blob** ppErrors);   // 0x00000001409EB580
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

template <class T> inline void SafeRelease_1409B4A00(T*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = nullptr;
    }
}
inline bool Either_1409B4A00(bool a, bool b)
{
    return a | b;
}
inline bool HasFlag_1409B4A00(unsigned int nFlags, unsigned int nFlag)
{
    return (nFlags & nFlag) != 0;
}

// pm_dx12::Device::CreateRootSignature: writes down where each descriptor range lies, for the device's own use, then has
// Direct3D 12 make the root signature.
// 0x00000001409B4A00
Error_1409D5910 Device_1409B4A00::CreateRootSignature(const RootSignatureDesc_1409B4A00* pDesc, RootSignature_1409B4A00** ppRootSignature)
{ RootSignature_1409B4A00** l_ppRootSignature = ppRootSignature;
    Layout_1409B4A00 tLayout(pAllocator);
    const unsigned long long nRootSignatureAt = tLayout.Add<RootSignature_1409B4A00>(1);
    const unsigned long long nSlotsAt = tLayout.Add<Slot_1409B4A00>(pDesc->nSlots);
    unsigned int nTotalRanges = 0;
    unsigned long long anRangesAt[64];
    for (unsigned int i = 0; i < pDesc->nSlots; ++i)
    {
        const SlotDesc_1409B4A00* pSlotDesc = &pDesc->pSlots[i];
        if (pSlotDesc->nType == SLOT_TABLE)
        {
            const TableDesc_1409B4A00* pTable = &pSlotDesc->tTable;
            anRangesAt[i] = tLayout.Add<Range_1409B4A00>(pTable->nRanges);
            nTotalRanges += pTable->nRanges;
        }
    }
    tLayout.Allocate();
    RootSignature_1409B4A00* pRootSignature = new (tLayout.pMemory + nRootSignatureAt) RootSignature_1409B4A00();
    auto tClean = [&]
    {
        if (pRootSignature)
        {
            SafeRelease_1409B4A00(pRootSignature->pRootSignature);
            pAllocator->Free(pRootSignature);
        }
    };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);

    pRootSignature->nSlots = pDesc->nSlots;
    pRootSignature->pSlots = tLayout.Get<Slot_1409B4A00>(nSlotsAt, pDesc->nSlots);
    unsigned int nOffset = 0;
    for (unsigned int i = 0; i < pDesc->nSlots; ++i)
    {
        const SlotDesc_1409B4A00* pSlotDesc = &pDesc->pSlots[i];
        switch (pSlotDesc->nType)
        {
        case SLOT_TABLE:
        {
            const TableDesc_1409B4A00* pTable = &pSlotDesc->tTable;
            Slot_1409B4A00* pSlot = &pRootSignature->pSlots[i];
            pSlot->pRanges = tLayout.Get<Range_1409B4A00>(anRangesAt[i]);
            pSlot->nRanges = pTable->nRanges;
            pSlot->nOffset = nOffset;
            pSlot->nCount = 0;
            pSlot->bStatic = HasFlag_1409B4A00(pTable->nFlags, 1);
            for (unsigned int j = 0; j < pTable->nRanges; ++j)
            {
                const RangeDesc_1409B4A00* pRangeDesc = &pTable->pRanges[j];
                Range_1409B4A00* pRange = &pSlot->pRanges[j];
                pRange->nVisibility = pRangeDesc->nVisibility;
                pRange->nKind = g_000000014158E948[pRangeDesc->nType];
                pRange->nFirst = pRangeDesc->nFirst;
                pRange->nOffset = pSlot->nCount;
                pRange->nCount = pRangeDesc->nCount;
                if (pRange->nCount != 0xFFFFFFFF)
                {
                    pSlot->bStatic &= nBindingTier >= (pRange->nKind == RANGE_CONSTANT ? BINDING_TIER_2 : BINDING_TIER_1);
                    pSlot->nCount += pRangeDesc->nCount;
                }
            }
            nOffset += pSlot->nCount;
            break;
        }
        }
    }

    ID3D10Blob* pBlob = nullptr;
    ID3D10Blob* pErrors = nullptr;
    auto tCleanBlobs = [&]
    {
        SafeRelease_1409B4A00(pBlob);
        SafeRelease_1409B4A00(pErrors);
    };
    Guard_1409B17F0<decltype(tCleanBlobs)> tBlobGuard(tCleanBlobs);

    D3D12_ROOT_PARAMETER1* pParameters = (D3D12_ROOT_PARAMETER1*)_alloca(pDesc->nSlots * sizeof(D3D12_ROOT_PARAMETER1));
    D3D12_DESCRIPTOR_RANGE1* pRanges = (D3D12_DESCRIPTOR_RANGE1*)_alloca(nTotalRanges * sizeof(D3D12_DESCRIPTOR_RANGE1));
    D3D12_DESCRIPTOR_RANGE1* pRange = pRanges;
    for (unsigned int i = 0; i < pDesc->nSlots; ++i)
    {
        D3D12_ROOT_PARAMETER1* pParameter = &pParameters[i];
            VanishingLoop(1);
        const SlotDesc_1409B4A00* pSlotDesc = &pDesc->pSlots[i];
        switch (pSlotDesc->nType)
        {
        case SLOT_TABLE:
        {
            const TableDesc_1409B4A00* pTable = &pSlotDesc->tTable;
            pParameter->ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
            pParameter->DescriptorTable.pDescriptorRanges = pRange;
            const bool bStatic = HasFlag_1409B4A00(pTable->nFlags, 1);
            const bool bLate = HasFlag_1409B4A00(pTable->nFlags, 2);
            D3D12_SHADER_VISIBILITY nVisibility = (D3D12_SHADER_VISIBILITY)-1;
            { unsigned int j = 0; while ( j < pTable->nRanges)
            {
                const RangeDesc_1409B4A00* pRangeDesc = &pTable->pRanges[j];
                switch (pRangeDesc->nType)
                {
                case 2:
                    pRange->RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_CBV;
                    pRange->Flags = Either_1409B4A00(bStatic, bLate) ? D3D12_DESCRIPTOR_RANGE_FLAG_DESCRIPTORS_VOLATILE : D3D12_DESCRIPTOR_RANGE_FLAG_DATA_STATIC;
                    break;
                case 0:
                case 1:
                case 3:
                case 8:
                    pRange->RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
                    pRange->Flags = Either_1409B4A00(bStatic, bLate) ? D3D12_DESCRIPTOR_RANGE_FLAG_DATA_VOLATILE | D3D12_DESCRIPTOR_RANGE_FLAG_DESCRIPTORS_VOLATILE : D3D12_DESCRIPTOR_RANGE_FLAG_DATA_VOLATILE;
                    break;
                case 4:
                case 5:
                case 6:
                case 9:
                    pRange->RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_UAV;
                    pRange->Flags = Either_1409B4A00(bStatic, bLate) ? D3D12_DESCRIPTOR_RANGE_FLAG_DESCRIPTORS_VOLATILE : D3D12_DESCRIPTOR_RANGE_FLAG_DATA_VOLATILE;
                    break;
                case 7:
                    pRange->RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
                    pRange->Flags = Either_1409B4A00(bStatic, bLate) ? D3D12_DESCRIPTOR_RANGE_FLAG_DESCRIPTORS_VOLATILE : D3D12_DESCRIPTOR_RANGE_FLAG_NONE;
                    break;
                }
                // Older drivers of one maker want every range volatile
                if (pAdapter->n80 > 0 && nVendor == 5 && nDriver < 0x4563)
                {
                    pRange->Flags = D3D12_DESCRIPTOR_RANGE_FLAG_DESCRIPTORS_VOLATILE;
                }
                const D3D12_SHADER_VISIBILITY nRangeVisibility = g_000000014158EA58[pRangeDesc->nVisibility];
                if (j == 0)
                    nVisibility = nRangeVisibility;
                else if (nVisibility != nRangeVisibility)
                    nVisibility = D3D12_SHADER_VISIBILITY_ALL;
                pRange->NumDescriptors = pRangeDesc->nCount;
                pRange->BaseShaderRegister = pRangeDesc->nFirst;
                pRange->RegisterSpace = pRangeDesc->nSpace;
                pRange->OffsetInDescriptorsFromTableStart = D3D12_DESCRIPTOR_RANGE_OFFSET_APPEND;
                ++pRange;
                 ++j;
            } }
            pParameter->DescriptorTable.NumDescriptorRanges = (unsigned int)(pRange - pParameter->DescriptorTable.pDescriptorRanges);
            pParameter->ShaderVisibility = nVisibility;
            break;
        }
        case SLOT_BUFFER:
        {
            const BufferDesc_1409B4A00* pBuffer = &pSlotDesc->tBuffer;
            pParameter->ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
            pParameter->Descriptor.ShaderRegister = pBuffer->nRegister;
            pParameter->Descriptor.RegisterSpace = pBuffer->nSpace;
            pParameter->Descriptor.Flags = pBuffer->bVolatile ? D3D12_ROOT_DESCRIPTOR_FLAG_DATA_VOLATILE : D3D12_ROOT_DESCRIPTOR_FLAG_DATA_STATIC;
            pParameter->ShaderVisibility = g_000000014158EA58[pBuffer->nVisibility];
            break;
        }
        }
    }

    D3D12_STATIC_SAMPLER_DESC* pSamplers = (D3D12_STATIC_SAMPLER_DESC*)_alloca(pDesc->nSamplers * sizeof(D3D12_STATIC_SAMPLER_DESC));
    for (unsigned int i = 0; i < pDesc->nSamplers; ++i)
    {
        const SamplerDesc_1409B4A00* pSamplerDesc = &pDesc->pSamplers[i];
        D3D12_STATIC_SAMPLER_DESC* c_pSampler = &pSamplers[i]; D3D12_STATIC_SAMPLER_DESC* pSampler = c_pSampler;
        const D3D12_FILTER_TYPE nMin = g_000000014158EAE8[pSamplerDesc->nMinFilter];
        const D3D12_FILTER_TYPE nMag = g_000000014158EAE8[pSamplerDesc->nMagFilter];
        const D3D12_FILTER_TYPE nMip = g_000000014158EAE8[pSamplerDesc->nMipFilter];
        const D3D12_FILTER_REDUCTION_TYPE nReduction = g_000000014158EA40[pSamplerDesc->nReduction];
        const D3D12_FILTER nFilter = pSamplerDesc->nMaxAnisotropy > 1 ? D3D12_ENCODE_ANISOTROPIC_FILTER(nReduction) : D3D12_ENCODE_BASIC_FILTER(nMin, nMag, nMip, nReduction);
        pSampler->Filter = nFilter;
        pSampler->AddressU = g_000000014158E9C8[pSamplerDesc->nAddressU];
        pSampler->AddressV = g_000000014158E9C8[pSamplerDesc->nAddressV];
        pSampler->AddressW = g_000000014158E9C8[pSamplerDesc->nAddressW];
        pSampler->MipLODBias = pSamplerDesc->fLodBias;
        pSampler->MaxAnisotropy = pSamplerDesc->nMaxAnisotropy;
        pSampler->ComparisonFunc = g_000000014158E918[pSamplerDesc->nCompare];
        pSampler->BorderColor = g_000000014158EAD8[pSamplerDesc->nBorder];
        pSampler->MinLOD = pSamplerDesc->fMinLod;
        pSampler->MaxLOD = pSamplerDesc->fMaxLod;
        pSampler->ShaderRegister = pSamplerDesc->nRegister;
        pSampler->RegisterSpace = 0;
        pSampler->ShaderVisibility = g_000000014158EA58[pSamplerDesc->nVisibility];
    }

    D3D12_ROOT_SIGNATURE_FLAGS nFlags = D3D12_ROOT_SIGNATURE_FLAG_NONE;
    if (pDesc->nFlags & 1)
        nFlags |= D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
    if (pDesc->nFlags & 2)
        nFlags |= D3D12_ROOT_SIGNATURE_FLAG_ALLOW_STREAM_OUTPUT;
    if (pDesc->nFlags & 8)
        nFlags = D3D12_ROOT_SIGNATURE_FLAG_LOCAL_ROOT_SIGNATURE;

    D3D12_VERSIONED_ROOT_SIGNATURE_DESC tDesc;
    tDesc.Version = D3D_ROOT_SIGNATURE_VERSION_1_1;
    tDesc.Desc_1_1.NumParameters = pDesc->nSlots;
    tDesc.Desc_1_1.pParameters = pParameters;
    tDesc.Desc_1_1.NumStaticSamplers = pDesc->nSamplers;
    tDesc.Desc_1_1.pStaticSamplers = pSamplers;
    tDesc.Desc_1_1.Flags = nFlags;

    {
        const Error_1409D5910 tError = sub_00000001409EB580(&tDesc, &pBlob, &pErrors);
        if (tError.nCode)
            return tError;
    }
    const long hResult = pDevice->CreateRootSignature(0, pBlob->GetBufferPointer(), pBlob->GetBufferSize(), __uuidof(ID3D12RootSignature), (void**)&pRootSignature->pRootSignature);
    if (hResult < 0)
    {
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateRootSignature", MakeResult(hResult), "CreateRootSignature Failed");
    }
    *l_ppRootSignature = pRootSignature;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
