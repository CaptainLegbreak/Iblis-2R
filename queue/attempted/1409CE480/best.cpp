#include <intrin.h>
#include <string.h>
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

inline long NextId_1409CE480()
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
struct Resource_A49320 : IUnknown_1409CB600
{
};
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

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
    bool Failed() const { return nCode != 0; }
};

struct SwapChainDesc_1409CE480;
struct Instance_1409CE480;
struct Interface_1409CE480;

struct Extent_1409CE480
{
    int aValues[4];
};

struct DxgiDevice_1409CE480 : IUnknown_1409CB600
{
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetState(void* pFirst, void* pSecond);   // 0x50
};
// The swap chain as DXGI's part of the renderer keeps it
struct DxgiSwapChain_1409CE480
{
    DxgiDevice_1409CE480* pDevice = nullptr;  // 0x00
    void* p08 = nullptr;                // 0x08
    IUnknown_1409CB600* p10 = nullptr;  // 0x10
    IUnknown_1409CB600* p18 = nullptr;  // 0x18
    IUnknown_1409CB600* p20 = nullptr;  // 0x20
    IUnknown_1409CB600* p28 = nullptr;  // 0x28
    void* p30 = nullptr;                // 0x30
    bool bActive = false;               // 0x38
    bool b39 = false;                   // 0x39
    int n3C = 0;                        // 0x3C
    Extent_1409CE480 t40 = {};                // 0x40
    int n50 = 0;                        // 0x50
    Extent_1409CE480 a54[3] = {};             // 0x54
};

struct BufferDesc_1409CE480
{
    int a00[3];
};
struct Buffer_1409CE480
{
    long nId = NextId_1409CE480();   // 0x00
    IUnknown_1409CB600* pResource = nullptr;   // 0x08
    BufferDesc_1409CE480 tDesc = {};          // 0x10
};
struct RenderTargetView_1409CE480
{
    long nId = NextId_1409CE480();   // 0x00
    void* p08 = nullptr;                // 0x08
    Descriptor_A49320 tView = {};       // 0x10
    Extent_1409CE480 t20 = {};                // 0x20
    unsigned char nFormat = 0x88;       // 0x30
    unsigned char n31 = 0;              // 0x31
    int n34 = 0;                        // 0x34
};
struct View_1409CE480
{
    long nId = NextId_1409CE480();   // 0x00
    Descriptor_A49320 tView;            // 0x08

    View_1409CE480() {}
};

struct SwapChain_1409CE480
{
    long nId = NextId_1409CE480();   // 0x000
    DxgiSwapChain_1409CE480 tDxgi;            // 0x008
    Buffer_1409CE480 tBuffer;                 // 0x090
    RenderTargetView_1409CE480 tTexture;        // 0x0B0
    View_1409CE480 tTargetView;               // 0x0E8
    View_1409CE480 tShaderView;               // 0x100
    void* p118;                         // 0x118
};

struct Renderer_1409CE480
{
    char unk00[0x28];
    Instance_1409CE480* pInstance;            // 0x28
};

struct Device_1409CE480
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x010
    char unk018[8];
    Renderer_1409CE480* pRenderer;            // 0x020
    char unk028[0x58 - 0x28];
    Interface_1409CE480* pDevice;             // 0x058
    char unk060[0x2B4 - 0x60];
    int nBufferCount;                   // 0x2B4

    Error_1409D5910 CreateSwapChain(const SwapChainDesc_1409CE480* pDesc, SwapChain_1409CE480** ppSwapChain);
    void DestroySwapChain(SwapChain_1409CE480* pSwapChain);
    Error_1409D5910 Get(SwapChain_1409CE480* pSwapChain, const SwapChainDesc_1409CE480* pDesc);   // 0x00000001409D4C00
};
struct Instance_1409CE480
{
    Error_1409D5910 sub_00000001409A5410(DxgiSwapChain_1409CE480* pSwapChain, const SwapChainDesc_1409CE480* pDesc, Interface_1409CE480* pDevice, int nBufferCount);   // 0x00000001409A5410
};

template <typename T> inline void SafeRelease(T*& pObject)
{
    if (pObject)
    {
        pObject->Release();
        pObject = nullptr;
    }
}

// These two stand in this unit because the caller knows that they leave their first argument alone.
// 0x00000001409A5990
static __declspec(noinline) void sub_00000001409A5990(void* pThis, DxgiSwapChain_1409CE480* pResources)
{
    DxgiDevice_1409CE480* pDevice = pResources->pDevice;
    [&]() -> void
    {
        if (pResources->bActive)
        {
            if (pDevice)
                pDevice->SetState(nullptr, nullptr);
        }
        SafeRelease(pResources->p10);
        SafeRelease(pResources->p18);
        SafeRelease(pResources->p20);
        SafeRelease(pResources->p28);
        SafeRelease(pResources->pDevice);
    }();
}
// 0x00000001409D5260
static __declspec(noinline) void sub_00000001409D5260(void* pThis, SwapChain_1409CE480* pTarget)
{
    SafeRelease(pTarget->tBuffer.pResource);
    SafeRelease(pTarget->tTexture.tView.resource);
    SafeRelease(pTarget->tTargetView.tView.resource);
    SafeRelease(pTarget->tShaderView.tView.resource);
}

inline void Device_1409CE480::DestroySwapChain(SwapChain_1409CE480* pSwapChain)
{
    if (pSwapChain)
    {
        sub_00000001409D5260(this, pSwapChain);
        sub_00000001409A5990(this, &pSwapChain->tDxgi);
        pAllocator->Free(pSwapChain);
    }
}

inline bool Check_1409CE480(const Error_1409D5910& t, Error_1409D5910* pOut)
{
    *pOut = t;
    for (int nNone = 0; nNone < 0; ++nNone) {}   // non-original
    return t.Failed();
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

// Creates a swap chain: DXGI's part first, then the views of its buffers. A half-made one is destroyed again.
// 0x00000001409CE480
Error_1409D5910 Device_1409CE480::CreateSwapChain(const SwapChainDesc_1409CE480* pDesc, SwapChain_1409CE480** ppSwapChain)
{
    SwapChain_1409CE480* pSwapChain = new (pAllocator->Allocate(sizeof(SwapChain_1409CE480), 8)) SwapChain_1409CE480();
    auto tClean = [&] { DestroySwapChain(pSwapChain); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    Error_1409D5910 tError = pRenderer->pInstance->sub_00000001409A5410(&pSwapChain->tDxgi, pDesc, pDevice, nBufferCount);
    if (tError.Failed())
        return tError;
    Error_1409D5910 tViewError;
    if (Check_1409CE480(Get(pSwapChain, pDesc), &tViewError))
        return tViewError;
    *ppSwapChain = pSwapChain;
    tGuard.Dismiss();
    return Error_1409D5910(0);
}
