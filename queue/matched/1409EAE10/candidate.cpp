#include <new>
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Tagged_00000001409D64F0;
void sub_00000001409D64F0(Tagged_00000001409D64F0* pThis);   // 0x00000001409D64F0


// blz::function: the object it holds lives in the slot when it fits (bit 0 clear), else on the heap (bit 0 set; 1 alone
// is empty). Only the first slot of the object's table is declared.
struct FunctionImplBase_1409EAE10
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
struct Function_1409EAE10
{
    unsigned long long nValue;          // 0x00
    char aStorage[0x20];                // 0x08

    Function_1409EAE10() { nValue = 1; }
    FunctionImplBase_1409EAE10* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_1409EAE10*)(nValue & ~1ull) : (FunctionImplBase_1409EAE10*)this;
    }
    template <class Impl, class Callable> void Set(const Callable& tCallable)
    {
        void* pMemory = this;
        if (sizeof(Impl) > sizeof(Function_1409EAE10))
        {
            pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Impl), 0x10);
            if (pMemory != this)
                nValue = (unsigned long long)pMemory | 1;
        }
        new (pMemory) Impl(tCallable);
    }
};

struct SwapChainDesc_1409EAE10
{
    int a00[6];                         // 0x00
    int nWidth;                         // 0x18
    int nHeight;                        // 0x1C
    int a20[3];                         // 0x20
    int nUsage;                         // 0x2C
    int a30[2];                         // 0x30
};
struct Device_1409EAE10;
struct SwapChain_1409EAE10;

// The callbacks' captures.
struct __declspec(align(8)) AfterCaptures_1409EAE10
{
    Device_1409EAE10* pDevice;                // 0x00
    SwapChain_1409EAE10* pSwapChain;          // 0x08
    SwapChainDesc_1409EAE10 tDesc;            // 0x10
};
struct AfterCallable_1409EAE10
{
    AfterCaptures_1409EAE10 tCaptures;        // 0x00

    AfterCallable_1409EAE10(const AfterCaptures_1409EAE10& t) : tCaptures(t) {}
    AfterCallable_1409EAE10(const AfterCallable_1409EAE10& t) : tCaptures(t.tCaptures) {}
};
struct BeforeCallable_1409EAE10
{
    Device_1409EAE10* pDevice;                // 0x00
    SwapChain_1409EAE10* pSwapChain;          // 0x08

    BeforeCallable_1409EAE10(Device_1409EAE10* pD, SwapChain_1409EAE10* pS) : pDevice(pD), pSwapChain(pS) {}
    BeforeCallable_1409EAE10(const BeforeCallable_1409EAE10& t) : pDevice(t.pDevice), pSwapChain(t.pSwapChain) {}
};
struct AfterImpl_1409EAE10 : FunctionImplBase_1409EAE10, AfterCallable_1409EAE10
{
    AfterImpl_1409EAE10(const AfterCallable_1409EAE10& t) : AfterCallable_1409EAE10(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
};
struct BeforeImpl_1409EAE10 : FunctionImplBase_1409EAE10, BeforeCallable_1409EAE10
{
    BeforeImpl_1409EAE10(const BeforeCallable_1409EAE10& t) : BeforeCallable_1409EAE10(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
};

// Called before the buffers go (void()) and after, with the new ones.
struct BeforeFunction_1409EAE10 : Function_1409EAE10
{
    BeforeFunction_1409EAE10(const BeforeCallable_1409EAE10& t) { Set<BeforeImpl_1409EAE10>(t); }
    ~BeforeFunction_1409EAE10()
    {
        if (FunctionImplBase_1409EAE10* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct AfterFunction_1409EAE10 : Function_1409EAE10
{
    AfterFunction_1409EAE10(const AfterCallable_1409EAE10& t) { Set<AfterImpl_1409EAE10>(t); }
    ~AfterFunction_1409EAE10()
    {
        if (FunctionImplBase_1409EAE10* pObject = Get())
        {
            pObject->Destroy(0);
            sub_00000001409D64F0((Tagged_00000001409D64F0*)this);
        }
    }
};
struct DxgiSwapChain_1409EAE10;
// pm_dxgi::Instance
struct DxgiInstance_1409EAE10
{
    Error_1409D5910 sub_00000001409A6160(DxgiSwapChain_1409EAE10* pSwapChain, const SwapChainDesc_1409EAE10* pDesc, const BeforeFunction_1409EAE10& tBefore, const AfterFunction_1409EAE10& tAfter);   // 0x00000001409A6160
};
struct Api_1409EAE10
{
    char unk00[0x20];
    DxgiInstance_1409EAE10* pDxgi;            // 0x20
};

struct HWND__;
struct tagRECT { long left; long top; long right; long bottom; };
extern "C" __declspec(dllimport) int GetClientRect(HWND__* hWnd, tagRECT* pRect);

struct DXGI_SAMPLE_DESC { unsigned int Count; unsigned int Quality; };
struct D3D12_RESOURCE_DESC
{
    int Dimension;                      // 0x00
    unsigned long long Alignment;       // 0x08
    unsigned long long Width;           // 0x10
    unsigned int Height;                // 0x18
    unsigned short DepthOrArraySize;    // 0x1C
    unsigned short MipLevels;           // 0x1E
    int Format;                         // 0x20
    DXGI_SAMPLE_DESC SampleDesc;        // 0x24
    int Layout;                         // 0x2C
    int Flags;                          // 0x30
};
struct Resource_1409EAE10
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
    virtual D3D12_RESOURCE_DESC* GetDesc(D3D12_RESOURCE_DESC* pResult);   // 0x50
};

struct SwapChain_1409EAE10
{
    char unk00[8];
    int tDxgi;                          // 0x08
    HWND__* hWnd;                       // 0x10
    char unk18[0x48 - 0x18];
    tagRECT tClient;                    // 0x48
    int nUsage;                         // 0x58
    char unk5C[0xB0 - 0x5C];
    Resource_1409EAE10* pBuffer;              // 0xB0
};

struct Device_1409EAE10
{
    char unk000[0x30];
    Api_1409EAE10* pApi;                      // 0x030
    char unk038[0x70 - 0x38];
    void* pComposition;                 // 0x070

    Error_1409D5910 UpdateSwapChain(SwapChain_1409EAE10* pSwapChain, const SwapChainDesc_1409EAE10* pDesc);
    void sub_00000001409B8DE0(SwapChain_1409EAE10* pSwapChain);   // 0x00000001409B8DE0
    Error_1409D5910 sub_00000001409B8910(SwapChain_1409EAE10* pSwapChain, const SwapChainDesc_1409EAE10* pDesc);   // 0x00000001409B8910
};

// pm_dx12::Device::UpdateSwapChain: without a DXGI swap chain it makes the buffers again when the size changed;
// otherwise it hands the change to the DXGI side, with what to do before the buffers go and after.
// 0x00000001409EAE10
Error_1409D5910 Device_1409EAE10::UpdateSwapChain(SwapChain_1409EAE10* pSwapChain, const SwapChainDesc_1409EAE10* pDesc)
{
    if (pComposition)
    {
        pSwapChain->nUsage = pDesc->nUsage;
        int nWidth;
        int nHeight;
        if (pDesc->nWidth && pDesc->nHeight)
        {
            nWidth = pDesc->nWidth;
            nHeight = pDesc->nHeight;
        }
        else
        {
            tagRECT tRect;
            GetClientRect(pSwapChain->hWnd, &tRect);
            nWidth = tRect.right - tRect.left;
            nHeight = tRect.bottom - tRect.top;
        }
        D3D12_RESOURCE_DESC tDesc;
        pSwapChain->pBuffer->GetDesc(&tDesc);
        if ((int)tDesc.Width == nWidth && (int)tDesc.Height == nHeight)
            return Error_1409D5910(0);
        GetClientRect(pSwapChain->hWnd, &pSwapChain->tClient);
        sub_00000001409B8DE0(pSwapChain);
        return sub_00000001409B8910(pSwapChain, pDesc);
    }
    else
    {
        AfterFunction_1409EAE10 tAfter(AfterCaptures_1409EAE10{ this, pSwapChain, *pDesc });
        BeforeFunction_1409EAE10 tBefore(BeforeCallable_1409EAE10(this, pSwapChain));
        return pApi->pDxgi->sub_00000001409A6160((DxgiSwapChain_1409EAE10*)&pSwapChain->tDxgi, pDesc, tBefore, tAfter);
    }
}
