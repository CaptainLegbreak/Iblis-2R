extern "C" void* __cdecl _alloca(unsigned long long nSize);
#pragma intrinsic(_alloca)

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

// The Direct3D 12 types, as d3d12.h has them.
struct D3D12_DESCRIPTOR_RANGE
{
    int RangeType;                              // 0x00
    unsigned int NumDescriptors;                // 0x04
    unsigned int BaseShaderRegister;            // 0x08
    unsigned int RegisterSpace;                 // 0x0C
    unsigned int OffsetInDescriptorsFromTableStart;   // 0x10
};
struct D3D12_DESCRIPTOR_RANGE1
{
    int RangeType;                              // 0x00
    unsigned int NumDescriptors;                // 0x04
    unsigned int BaseShaderRegister;            // 0x08
    unsigned int RegisterSpace;                 // 0x0C
    int Flags;                                  // 0x10
    unsigned int OffsetInDescriptorsFromTableStart;   // 0x14
};
struct D3D12_ROOT_CONSTANTS
{
    unsigned int ShaderRegister;                // 0x00
    unsigned int RegisterSpace;                 // 0x04
    unsigned int Num32BitValues;                // 0x08
};
struct D3D12_ROOT_DESCRIPTOR_TABLE
{
    unsigned int NumDescriptorRanges;           // 0x00
    const D3D12_DESCRIPTOR_RANGE* pDescriptorRanges;    // 0x08
};
struct D3D12_ROOT_DESCRIPTOR_TABLE1
{
    unsigned int NumDescriptorRanges;           // 0x00
    const D3D12_DESCRIPTOR_RANGE1* pDescriptorRanges;   // 0x08
};
struct D3D12_ROOT_DESCRIPTOR
{
    unsigned int ShaderRegister;                // 0x00
    unsigned int RegisterSpace;                 // 0x04
};
struct D3D12_ROOT_DESCRIPTOR1
{
    unsigned int ShaderRegister;                // 0x00
    unsigned int RegisterSpace;                 // 0x04
    int Flags;                                  // 0x08
};
struct D3D12_ROOT_PARAMETER
{
    int ParameterType;                          // 0x00
    union
    {
        D3D12_ROOT_DESCRIPTOR_TABLE DescriptorTable;    // 0x08
        D3D12_ROOT_CONSTANTS Constants;
        D3D12_ROOT_DESCRIPTOR Descriptor;
    };
    int ShaderVisibility;                       // 0x18
};
struct D3D12_ROOT_PARAMETER1
{
    int ParameterType;                          // 0x00
    union
    {
        D3D12_ROOT_DESCRIPTOR_TABLE1 DescriptorTable;   // 0x08
        D3D12_ROOT_CONSTANTS Constants;
        D3D12_ROOT_DESCRIPTOR1 Descriptor;
    };
    int ShaderVisibility;                       // 0x18
};
struct D3D12_STATIC_SAMPLER_DESC;
struct D3D12_ROOT_SIGNATURE_DESC
{
    unsigned int NumParameters;                 // 0x00
    const D3D12_ROOT_PARAMETER* pParameters;    // 0x08
    unsigned int NumStaticSamplers;             // 0x10
    const D3D12_STATIC_SAMPLER_DESC* pStaticSamplers;   // 0x18
    int Flags;                                  // 0x20
};
struct D3D12_ROOT_SIGNATURE_DESC1
{
    unsigned int NumParameters;                 // 0x00
    const D3D12_ROOT_PARAMETER1* pParameters;   // 0x08
    unsigned int NumStaticSamplers;             // 0x10
    const D3D12_STATIC_SAMPLER_DESC* pStaticSamplers;   // 0x18
    int Flags;                                  // 0x20
};
struct D3D12_VERSIONED_ROOT_SIGNATURE_DESC
{
    int Version;                                // 0x00
    D3D12_ROOT_SIGNATURE_DESC1 Desc_1_1;        // 0x08
};
struct ID3DBlob
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* GetBufferPointer();           // 0x18
};
struct ID3D12Device_1409EB580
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
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual long GetDeviceRemovedReason();   // 0x128
};

struct Api_1409EB580
{
    char unk00[0x40];
    long (*pfnSerializeRootSignature)(const D3D12_ROOT_SIGNATURE_DESC* pDesc, int nVersion, ID3DBlob** ppBlob, ID3DBlob** ppError);     // 0x40
    long (*pfnSerializeVersionedRootSignature)(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pDesc, ID3DBlob** ppBlob, ID3DBlob** ppError);   // 0x48
};

struct Device_1409EB580
{
    char unk000[0x20];
    int nRootSignatureVersion;                  // 0x020
    char unk024[0x30 - 0x24];
    Api_1409EB580* pApi;                              // 0x030
    char unk038[0x68 - 0x38];
    ID3D12Device_1409EB580* pDevice;                  // 0x068

    __forceinline Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    Error_1409D5910 sub_00000001409AF6D0(long hResult);   // 0x00000001409AF6D0
    Error_1409D5910 SerializeVersionedRootSignature(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pDesc, ID3DBlob** ppSignature, ID3DBlob** ppError);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// pm_dx12::Device::SerializeVersionedRootSignature: where the runtime knows only version 1.0, the description is
// rewritten in its older form on the stack first.
// 0x00000001409EB580
Error_1409D5910 Device_1409EB580::SerializeVersionedRootSignature(const D3D12_VERSIONED_ROOT_SIGNATURE_DESC* pDesc, ID3DBlob** ppSignature, ID3DBlob** ppError)
{
    if (nRootSignatureVersion == 2)
    {
        const long hResult = pApi->pfnSerializeVersionedRootSignature(pDesc, ppSignature, ppError);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx12::Device::SerializeVersionedRootSignature", sub_00000001409AF6D0(hResult),
                "D3D12SerializeVersionedRootSignature Failed\n\t%s", (const char*)(*ppError)->GetBufferPointer());
        }
    }
    else
    {
        const unsigned int nSlots = pDesc->Desc_1_1.NumParameters;
        const D3D12_ROOT_PARAMETER1* pParameters1 = pDesc->Desc_1_1.pParameters;
        unsigned int nRanges = 0;
        for (unsigned int i = 0; i < nSlots; ++i)
        {
            const D3D12_ROOT_PARAMETER1& tFrom = pParameters1[i];
            if (tFrom.ParameterType == 0)
                nRanges += tFrom.DescriptorTable.NumDescriptorRanges;
        }
        D3D12_ROOT_PARAMETER* pParameters = (D3D12_ROOT_PARAMETER*)_alloca((unsigned long long)nSlots * sizeof(D3D12_ROOT_PARAMETER));
        D3D12_DESCRIPTOR_RANGE* pRanges = (D3D12_DESCRIPTOR_RANGE*)_alloca((unsigned long long)nRanges * sizeof(D3D12_DESCRIPTOR_RANGE));
        unsigned int nRangeOffset = 0;
        for (unsigned int i = 0; i < nSlots; ++i)
        {
            const D3D12_ROOT_PARAMETER1& tFrom = pParameters1[i];
            D3D12_ROOT_PARAMETER& tTo = pParameters[i];
            tTo.ParameterType = tFrom.ParameterType;
            switch (tTo.ParameterType)
            {
            case 0:
            {
                const unsigned int nTableRanges = tFrom.DescriptorTable.NumDescriptorRanges;
                tTo.DescriptorTable.NumDescriptorRanges = nTableRanges;
                tTo.DescriptorTable.pDescriptorRanges = &pRanges[nRangeOffset];
                for (unsigned int j = 0; j < nTableRanges; ++j)
                {
                    const D3D12_DESCRIPTOR_RANGE1* pFromRanges = tFrom.DescriptorTable.pDescriptorRanges;
                    const D3D12_DESCRIPTOR_RANGE1& tRangeFrom = pFromRanges[j];
                    D3D12_DESCRIPTOR_RANGE& tRange = pRanges[nRangeOffset + j];
                    tRange.RangeType = tRangeFrom.RangeType;
                    tRange.NumDescriptors = tRangeFrom.NumDescriptors;
                    tRange.BaseShaderRegister = tRangeFrom.BaseShaderRegister;
                    tRange.RegisterSpace = tRangeFrom.RegisterSpace;
                    tRange.OffsetInDescriptorsFromTableStart = tRangeFrom.OffsetInDescriptorsFromTableStart;
                }
                nRangeOffset += nTableRanges;
                break;
            }
            case 1:
                tTo.Constants = tFrom.Constants;
                break;
            case 2:
            case 3:
            case 4:
                tTo.Descriptor.ShaderRegister = tFrom.Descriptor.ShaderRegister;
                tTo.Descriptor.RegisterSpace = tFrom.Descriptor.RegisterSpace;
                break;
            }
            tTo.ShaderVisibility = tFrom.ShaderVisibility;
        }
        D3D12_ROOT_SIGNATURE_DESC tDesc10;
        tDesc10.NumParameters = nSlots;
        tDesc10.pParameters = pParameters;
        tDesc10.NumStaticSamplers = pDesc->Desc_1_1.NumStaticSamplers;
        tDesc10.pStaticSamplers = pDesc->Desc_1_1.pStaticSamplers;
        tDesc10.Flags = pDesc->Desc_1_1.Flags;
        const long hResult = pApi->pfnSerializeRootSignature(&tDesc10, 1, ppSignature, ppError);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx12::Device::SerializeVersionedRootSignature", MakeResult(hResult),
                "D3D12SerializeRootSignature Failed\n\t%s", (const char*)(*ppError)->GetBufferPointer());
        }
    }
    return Error_1409D5910(0);
}
