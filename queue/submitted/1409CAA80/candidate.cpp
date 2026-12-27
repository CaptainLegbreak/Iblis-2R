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
extern const int g_000000014158F0F8[];   // 0x000000014158F0F8
extern const int g_000000014158F170[];   // 0x000000014158F170

struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11Buffer_1409CAA80 : IUnknown_1409CB600
{
};

struct D3D11_BUFFER_DESC_1409CAA80
{
    unsigned int ByteWidth;             // 0x00
    int Usage;                          // 0x04
    unsigned int BindFlags;             // 0x08
    unsigned int CPUAccessFlags;        // 0x0C
    unsigned int MiscFlags;             // 0x10
    unsigned int StructureByteStride;   // 0x14
};

struct ID3D11Device_1409CAA80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC_1409CAA80* pDesc, const void* pInitialData, ID3D11Buffer_1409CAA80** ppBuffer);   // 0x18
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

// What the caller asks for
struct BufferDesc_1409CAA80
{
    unsigned char nHeap;                // 0x00
    unsigned int nUsage;                // 0x04
    unsigned int nFlags;                // 0x08
    unsigned int nSize;                 // 0x0C
    unsigned int nStride;               // 0x10
    const char* szName;                 // 0x18
};
// The same in two words
struct PackedBufferDesc_1409CAA80
{
    unsigned int nHeap : 2;             // 0x00
    unsigned int nUsage : 14;
    unsigned int nFlags : 1;
    unsigned int nStride : 12;
    unsigned int nSize = 0;             // 0x04

    void Pack(const BufferDesc_1409CAA80* pDesc)
    {
        nHeap = pDesc->nHeap;
        nUsage = pDesc->nUsage;
        nFlags = pDesc->nFlags;
        nStride = pDesc->nStride;
        nSize = pDesc->nSize;
    }
};

struct Buffer_1409CAA80
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ID3D11Buffer_1409CAA80* pResource = nullptr;   // 0x08
    PackedBufferDesc_1409CAA80 tDesc;         // 0x10
    void* pMemory = nullptr;            // 0x18
    IUnknown_1409CB600* apViews[5] = {};              // 0x20
};

template <class T> inline void SafeRelease_1409CAA80(T*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = nullptr;
    }
}

struct Device_1409CAA80
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[0x58 - 0x18];
    ID3D11Device_1409CAA80* pDevice;          // 0x058
    char unk060[0x4D8 - 0x60];
    bool bThreaded;                     // 0x4D8

    Error_1409D5910 MakeResult(long hResult)
    {
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        return MakeError_1409D5910(hResult);
    }
    void DestroyBuffer(Buffer_1409CAA80* pBuffer)
    {
        if (pBuffer)
        {
            SafeRelease_1409CAA80(pBuffer->pResource);
            for (int i = 0; i < 5; ++i)
            {
                SafeRelease_1409CAA80(pBuffer->apViews[i]);
            }
            pAllocator->Free(pBuffer->pMemory);
            pAllocator->Free(pBuffer);
        }
    }
    Error_1409D5910 CreateBuffer(const BufferDesc_1409CAA80* pDesc, unsigned char nUnused, Buffer_1409CAA80** ppBuffer);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// Destroys what it holds when the scope is left, unless dismissed.
template <class F> struct Guard_1409CAA80
{
    F tFunc;
    bool bActive;

    Guard_1409CAA80(F f) : tFunc(f), bActive(true) {}
    // Stays a function of its own, as in the image; it has to be in this unit for the caller to know its registers.
    __declspec(noinline) ~Guard_1409CAA80()   // 0x00000001409D6090
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};
inline bool IsClear_1409CAA80(unsigned int n)
{
    return !n;
}

inline void AddFlag_1409CAA80(unsigned int& nFlags, unsigned int nFlag)
{
    nFlags |= nFlag;
}
inline const unsigned int& Max_1409CAA80(const unsigned int& a, const unsigned int& b)
{
    return a < b ? b : a;
}
inline void FillDesc_1409CAA80(D3D11_BUFFER_DESC_1409CAA80& tDesc, const BufferDesc_1409CAA80* pDesc)
{
    unsigned int nBind = 0;
    if (pDesc->nUsage & 0x1)
        nBind |= 0x2;
    if (pDesc->nUsage & 0x2)
        nBind |= 0x1;
    if (pDesc->nUsage & 0x4)
        nBind |= 0x4;
    if (pDesc->nUsage & 0x200)
        nBind |= 0x8;
    if (pDesc->nUsage & 0x400)
        nBind |= 0x80;
    if (pDesc->nUsage & 0x2000)
        nBind |= 0x10;
    unsigned int nMisc = 0;
    if (pDesc->nUsage & 0x10)
        nMisc |= 0x20;
    if (pDesc->nUsage & 0x20)
        nMisc |= 0x40;
    if (pDesc->nUsage & 0x8)
        nMisc |= 0x10;
    unsigned int nSize = pDesc->nSize;
    if (pDesc->nUsage & 0x8)
        nSize = Max_1409CAA80(nSize, 12u);
    tDesc.Usage = g_000000014158F0F8[pDesc->nHeap];
    tDesc.ByteWidth = nSize;
    tDesc.BindFlags = nBind;
    tDesc.CPUAccessFlags = g_000000014158F170[pDesc->nHeap];
    tDesc.MiscFlags = nMisc;
    tDesc.StructureByteStride = pDesc->nStride;
}

// pm_dx11::Device::CreateBuffer: a buffer in the card's memory, or plain memory for one that only the processor
// reads and writes. A buffer that has to be written at once is refused while the commands run on their own thread.
// 0x00000001409CAA80
Error_1409D5910 Device_1409CAA80::CreateBuffer(const BufferDesc_1409CAA80* pDesc, unsigned char nUnused, Buffer_1409CAA80** ppBuffer)
{
    if (pDesc->nFlags & 1 && bThreaded)
    {
        return Error_1409D5910(1);
    }
    Buffer_1409CAA80* pBuffer = new (pAllocator->Allocate(sizeof(Buffer_1409CAA80), 8)) Buffer_1409CAA80();
    auto tClean = [this, &pBuffer] { DestroyBuffer(pBuffer); };
    Guard_1409CAA80<decltype(tClean)> tGuard(tClean);
    pBuffer->tDesc.Pack(pDesc);
    if (pDesc->nHeap == 0 && IsClear_1409CAA80(pDesc->nFlags & 1) || pDesc->nHeap == 1)
    {
        pBuffer->pMemory = pAllocator->Allocate(pDesc->nSize, 16);
    }
    else
    {
        D3D11_BUFFER_DESC_1409CAA80 tDesc = {};
        FillDesc_1409CAA80(tDesc, pDesc);
        const long hResult = pDevice->CreateBuffer(&tDesc, nullptr, &pBuffer->pResource);
        if (hResult < 0)
        {
            return sub_00000001409A2A10(2, "pm_dx11::Device::CreateBuffer", MakeResult(hResult), "CreateBuffer Failed");
        }
    }
    *ppBuffer = pBuffer;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
