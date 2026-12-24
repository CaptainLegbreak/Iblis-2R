// pm_dx11::Device::CreateBufferView: a view object with the next id and a shader resource view of the buffer (raw,
// structured or typed, as the description says), kept under a key; on failure it reports and frees the object.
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

extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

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

struct IHandle_0000000140A49240
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Touch();                                   // +0x10
};

struct IObject_0000000140A49240
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void GetHandle(IHandle_0000000140A49240** ppHandle);    // +0x38
};

struct Key_0000000140A49240
{
    IObject_0000000140A49240* pObject;      // 0x00
    unsigned int nHash;                     // 0x08
    unsigned int nPacked;                   // 0x0C
};

void sub_0000000140A49240(Key_0000000140A49240* pThis, IObject_0000000140A49240* pObject, int nX, int nWidth, int nY, int nHeight);   // 0x0000000140A49240

struct IUnknown_140A3DAC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
};

struct D3D11_SHADER_RESOURCE_VIEW_DESC_140A3DAC0
{
    int Format;                             // 0x00
    int ViewDimension;                      // 0x04
    union
    {
        struct
        {
            unsigned int FirstElement;      // 0x08
            unsigned int NumElements;       // 0x0C
            unsigned int Flags;             // 0x10
        };
        void* apUnion[2];                   // 0x08
    };
};

struct ID3D11Resource_140A3DAC0;

struct ID3D11Device_140A3DAC0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual long CreateShaderResourceView(ID3D11Resource_140A3DAC0* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC_140A3DAC0* pDesc, IObject_0000000140A49240** ppView);   // 0x38
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38();
    virtual long GetDeviceRemovedReason();  // 0x138
};

struct Buffer_140A3DAC0
{
    char pad00[0x08];
    ID3D11Resource_140A3DAC0* pResource;    // 0x08
};

struct BufferViewDesc_140A3DAC0
{
    Buffer_140A3DAC0* pBuffer;              // 0x00
    unsigned char nKind;                    // 0x08: 0 raw, 1 structured, 2 typed
    unsigned int nOffset;                   // 0x0C
    unsigned int nCount;                    // 0x10
    unsigned char nFormat;                  // 0x14
};

extern const int g_00000001416711C0[];   // 0x00000001416711C0

// The view object: the next id and the key that holds the view.
struct BufferView_140A3DAC0
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    Key_0000000140A49240 tKey;              // 0x08

    ~BufferView_140A3DAC0()
    {
        if (tKey.pObject)
        {
            ((IUnknown_140A3DAC0*)tKey.pObject)->Release();
            tKey.pObject = nullptr;
        }
    }
};

template <class T>
static inline void Delete(IAllocator_415AEB00* pAllocator, T* pObject)
{
    if (pObject)
    {
        pObject->~T();
        pAllocator->Free(pObject);
    }
}

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A24400
{
    F tFunc;
    bool bActive;

    Guard_140A24400(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A24400()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

struct Device_140A3DAC0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_140A3DAC0* pDevice;        // 0x058

    Error_140A48600 sub_0000000140A15620(int nSeverity, const char* szFunction, Error_140A48600 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
    Error_140A48600 CreateBufferView(const BufferViewDesc_140A3DAC0* pDesc, BufferView_140A3DAC0** ppView);
};

// 0x0000000140A3DAC0
Error_140A48600 Device_140A3DAC0::CreateBufferView(const BufferViewDesc_140A3DAC0* pDesc, BufferView_140A3DAC0** ppView)
{
    Buffer_140A3DAC0* pBuffer = pDesc->pBuffer;
    BufferView_140A3DAC0* pView = new (pAllocator->Allocate(sizeof(BufferView_140A3DAC0), 8)) BufferView_140A3DAC0();
    auto tClean = [&]
    {
        if (pView)
        {
            pView->~BufferView_140A3DAC0();
            pAllocator->Free(pView);
        }
    };
    Guard_140A24400<decltype(tClean)> tGuard(tClean);
    D3D11_SHADER_RESOURCE_VIEW_DESC_140A3DAC0 tDesc = {};
    switch (pDesc->nKind)
    {
    case 0:
        tDesc.FirstElement = pDesc->nOffset >> 2;
        tDesc.NumElements = pDesc->nCount >> 2;
        tDesc.ViewDimension = 0xB;
        tDesc.Format = 0x27;
        tDesc.Flags = 1;
        break;
    case 1:
        tDesc.FirstElement = pDesc->nOffset;
        tDesc.NumElements = pDesc->nCount;
        tDesc.ViewDimension = 1;
        tDesc.Format = 0;
        break;
    case 2:
        tDesc.ViewDimension = 1;
        tDesc.Format = g_00000001416711C0[pDesc->nFormat];
        tDesc.FirstElement = pDesc->nOffset;
        tDesc.NumElements = pDesc->nCount;
        break;
    }
    IObject_0000000140A49240* pSrv = nullptr;
    if (pBuffer)
    {
        const long hCreate = pDevice->CreateShaderResourceView(pBuffer->pResource, &tDesc, &pSrv);
        if (hCreate < 0)
        {
            long hResult = hCreate;
            if (hResult == (long)0x887A0005)
                hResult = pDevice->GetDeviceRemovedReason();
            return sub_0000000140A15620(2, "pm_dx11::Device::CreateBufferView", MakeError_140A48600(hResult), "CreateShaderResourceView Failed");
        }
    }
    sub_0000000140A49240(&pView->tKey, pSrv, 0, 1, 0, 1);
    *ppView = pView;
    tGuard.Dismiss();
    return Error_140A48600(0);
}
