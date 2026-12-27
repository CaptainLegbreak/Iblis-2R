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

inline long NextId_1409CD9A0()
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
struct Identity_A49320 : IUnknown_1409CB600
{
};
// ID3D11View
struct Resource_A49320 : IUnknown_1409CB600
{
    virtual void GetDevice(void** ppDevice);
    virtual long GetPrivateData(const void* pId, unsigned int* pSize, void* pData);
    virtual long SetPrivateData(const void* pId, unsigned int nSize, const void* pData);
    virtual long SetPrivateDataInterface(const void* pId, const IUnknown_1409CB600* pData);
    virtual void GetIdentity(Identity_A49320** ppIdentity);   // 0x38 (GetResource)
};
struct ID3D11Resource_1409CD9A0;

// D3D11_UNORDERED_ACCESS_VIEW_DESC
struct D3D11_BUFFER_UAV_1409CD9A0
{
    unsigned int FirstElement;          // 0x00
    unsigned int NumElements;           // 0x04
    unsigned int Flags;                 // 0x08
};
struct D3D11_TEX3D_UAV_1409CD9A0
{
    unsigned int MipSlice;              // 0x00
    unsigned int FirstWSlice;           // 0x04
    unsigned int WSize;                 // 0x08
};
struct D3D11_UNORDERED_ACCESS_VIEW_DESC_1409CD9A0
{
    int Format;                         // 0x00
    int ViewDimension;                  // 0x04
    union
    {
        D3D11_BUFFER_UAV_1409CD9A0 Buffer;    // 0x08
        D3D11_TEX3D_UAV_1409CD9A0 Texture3D;  // 0x08
    };
};

struct ID3D11Device_1409CD9A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual long CreateUnorderedAccessView(ID3D11Resource_1409CD9A0* pResource, const D3D11_UNORDERED_ACCESS_VIEW_DESC_1409CD9A0* pDesc, Resource_A49320** ppView);   // 0x40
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

// A view and the identity of the resource behind it, as 0x1409D6630 fills it
struct Descriptor_A49320
{
    Resource_A49320* resource;          // 0x00
    unsigned int hash;                  // 0x08
    unsigned int format : 4;            // 0x0C
    unsigned int formatCopy : 4;
    unsigned int first : 11;
    unsigned int last : 11;
    unsigned int reserved : 2;
};

struct Buffer_1409CD9A0
{
    char unk00[8];
    ID3D11Resource_1409CD9A0* pResource;      // 0x08
};

// What the caller asks for
struct BufferViewDesc_1409CD9A0
{
    Buffer_1409CD9A0* pBuffer;                // 0x00
    unsigned char nType;                // 0x08 (raw, structured, typed)
    unsigned int nFirst;                // 0x0C
    unsigned int nCount;                // 0x10
    unsigned char nFormat;              // 0x14
};

struct RWBufferView_1409CD9A0
{
    long nId = NextId_1409CD9A0();   // 0x00
    Descriptor_A49320 tView;            // 0x08
    unsigned char nFormat;              // 0x18

    RWBufferView_1409CD9A0() = default;
};

extern const int g_000000014158F410[];   // 0x000000014158F410

struct Device_1409CD9A0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CD9A0* pDevice;    // 0x058

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    void DestroyView(RWBufferView_1409CD9A0* pView)
    {
        if (pView)
        {
            if (pView->tView.resource)
            {
                pView->tView.resource->Release();
                pView->tView.resource = nullptr;
            }
            pAllocator->Free(pView);
        }
    }
    Error_1409D5910 CreateRWBufferView(const BufferViewDesc_1409CD9A0* pDesc, RWBufferView_1409CD9A0** ppView);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// The setter of a writable view's descriptor. The eight arguments are the call's: the caller reserves room for all of
// them, though the setter reads only five and the compiler left out the rest.
// 0x00000001409D6630
static __declspec(noinline) void sub_00000001409D6630(Descriptor_A49320* p, Resource_A49320* resource, unsigned int format, unsigned int unused, unsigned int first, unsigned int count, unsigned int, unsigned int)
// iblis: differs the caller's frame has room for eight arguments, and the Debug call passes eight
{
    Identity_A49320* identity = nullptr;
    if (resource)
    {
        resource->GetIdentity(&identity);
        identity->Release();
    }
    p->resource = resource;
    unsigned long long hash = (unsigned long long)identity;
    hash ^= hash >> 33;
    hash *= 0xff51afd7ed558ccdull;
    hash ^= hash >> 33;
    hash *= 0xc4ceb9fe1a85ec53ull;
    hash ^= hash >> 33;
    p->hash = (unsigned int)hash;
    p->format = format;
    p->formatCopy = format;
    p->first = first;
    p->last = first + count - 1;
    p->reserved = 3;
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

// pm_dx11::Device::CreateRWBufferView: a view of a buffer that shaders write through; on failure it reports and
// destroys the view.
// 0x00000001409CD9A0
Error_1409D5910 Device_1409CD9A0::CreateRWBufferView(const BufferViewDesc_1409CD9A0* pDesc, RWBufferView_1409CD9A0** ppView)
{
    Buffer_1409CD9A0* pBuffer = pDesc->pBuffer;
    RWBufferView_1409CD9A0* pView = new (pAllocator->Allocate(sizeof(RWBufferView_1409CD9A0), 8)) RWBufferView_1409CD9A0();
    auto tClean = [&] { DestroyView(pView); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    D3D11_UNORDERED_ACCESS_VIEW_DESC_1409CD9A0 tViewDesc = {};
    switch (pDesc->nType)
    {
    case 0:
        pView->nFormat = 0;
        tViewDesc.ViewDimension = 1;
        tViewDesc.Format = 39;
        tViewDesc.Buffer.FirstElement = pDesc->nFirst / 4;
        tViewDesc.Buffer.NumElements = pDesc->nCount / 4;
        tViewDesc.Buffer.Flags = 1;
        break;
    case 1:
        pView->nFormat = 0;
        tViewDesc.ViewDimension = 1;
        tViewDesc.Format = 0;
        tViewDesc.Buffer.FirstElement = pDesc->nFirst;
        tViewDesc.Buffer.NumElements = pDesc->nCount;
        tViewDesc.Buffer.Flags = 0;
        break;
    case 2:
        pView->nFormat = pDesc->nFormat;
        tViewDesc.ViewDimension = 1;
        tViewDesc.Format = g_000000014158F410[pDesc->nFormat];
        tViewDesc.Buffer.FirstElement = pDesc->nFirst;
        tViewDesc.Buffer.NumElements = pDesc->nCount;
        tViewDesc.Buffer.Flags = 0;
        break;
    }
    Resource_A49320* pAccessView = nullptr;
    if (pBuffer)
    {
        const long hResult = pDevice->CreateUnorderedAccessView(pBuffer->pResource, &tViewDesc, &pAccessView);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateRWBufferView", MakeResult(hResult), "CreateUnorderedAccessView Failed");
        }
    }
    sub_00000001409D6630(&pView->tView, pAccessView, 0, 1, 0, 1, 1, 1);
    *ppView = pView;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
