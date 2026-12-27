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
struct FunctionImplBase_1409D0D30
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
struct Function_1409D0D30
{
    unsigned long long nValue;          // 0x00
    char aStorage[0x20];                // 0x08

    Function_1409D0D30() { nValue = 1; }
    FunctionImplBase_1409D0D30* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase_1409D0D30*)(nValue & ~1ull) : (FunctionImplBase_1409D0D30*)this;
    }
    template <class Impl, class Callable> void Set(const Callable& tCallable)
    {
        void* pMemory = this;
        if (sizeof(Impl) > sizeof(Function_1409D0D30))
        {
            pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Impl), 0x10);
            if (pMemory != this)
                nValue = (unsigned long long)pMemory | 1;
        }
        new (pMemory) Impl(tCallable);
    }
};

struct SwapChainDesc_1409D0D30
{
    int a00[6];                         // 0x00
    int nWidth;                         // 0x18
    int nHeight;                        // 0x1C
    int a20[3];                         // 0x20
    int nUsage;                         // 0x2C
    int a30[2];                         // 0x30
};
struct Device_1409D0D30;
struct SwapChain_1409D0D30;

// The callbacks' captures.
struct __declspec(align(8)) AfterCaptures_1409D0D30
{
    Device_1409D0D30* pDevice;                // 0x00
    SwapChain_1409D0D30* pSwapChain;          // 0x08
    SwapChainDesc_1409D0D30 tDesc;            // 0x10
};
struct AfterCallable_1409D0D30
{
    AfterCaptures_1409D0D30 tCaptures;        // 0x00

    AfterCallable_1409D0D30(const AfterCaptures_1409D0D30& t) : tCaptures(t) {}
    AfterCallable_1409D0D30(const AfterCallable_1409D0D30& t) : tCaptures(t.tCaptures) {}
};
struct BeforeCallable_1409D0D30
{
    Device_1409D0D30* pDevice;                // 0x00
    SwapChain_1409D0D30* pSwapChain;          // 0x08

    BeforeCallable_1409D0D30(Device_1409D0D30* pD, SwapChain_1409D0D30* pS) : pDevice(pD), pSwapChain(pS) {}
    BeforeCallable_1409D0D30(const BeforeCallable_1409D0D30& t) : pDevice(t.pDevice), pSwapChain(t.pSwapChain) {}
};
struct AfterImpl_1409D0D30 : FunctionImplBase_1409D0D30, AfterCallable_1409D0D30
{
    AfterImpl_1409D0D30(const AfterCallable_1409D0D30& t) : AfterCallable_1409D0D30(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
};
struct BeforeImpl_1409D0D30 : FunctionImplBase_1409D0D30, BeforeCallable_1409D0D30
{
    BeforeImpl_1409D0D30(const BeforeCallable_1409D0D30& t) : BeforeCallable_1409D0D30(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
};

// Called before the buffers go (void()) and after, with the new ones.
struct BeforeFunction_1409D0D30 : Function_1409D0D30
{
    BeforeFunction_1409D0D30(const BeforeCallable_1409D0D30& t) { Set<BeforeImpl_1409D0D30>(t); }
    ~BeforeFunction_1409D0D30()
    {
        if (FunctionImplBase_1409D0D30* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct AfterFunction_1409D0D30 : Function_1409D0D30
{
    AfterFunction_1409D0D30(const AfterCallable_1409D0D30& t) { Set<AfterImpl_1409D0D30>(t); }
    ~AfterFunction_1409D0D30()
    {
        if (FunctionImplBase_1409D0D30* pObject = Get())
        {
            pObject->Destroy(0);
            sub_00000001409D64F0((Tagged_00000001409D64F0*)this);
        }
    }
};

struct DxgiSwapChain_1409D0D30;
// pm_dxgi::Instance
struct DxgiInstance_1409D0D30
{
    Error_1409D5910 sub_00000001409A6160(DxgiSwapChain_1409D0D30* pSwapChain, const SwapChainDesc_1409D0D30* pDesc, const BeforeFunction_1409D0D30& tBefore, const AfterFunction_1409D0D30& tAfter);   // 0x00000001409A6160
};
struct SwapChain_1409D0D30
{
    char unk00[8];
    int tDxgi;                          // 0x08
};
struct Api_1409D0D30
{
    char unk00[0x28];
    DxgiInstance_1409D0D30* pDxgi;            // 0x28
};

struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
struct Lock_1409D0D30
{
    _RTL_SRWLOCK_STUB* pLock;
    explicit Lock_1409D0D30(_RTL_SRWLOCK_STUB* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1409D0D30() { ReleaseSRWLockExclusive(pLock); }
};

struct Worker_00000001409D43A0
{
    void WaitAll();   // 0x00000001409D43A0
};

struct Device_1409D0D30
{
    char unk000[0x20];
    Api_1409D0D30* pApi;                      // 0x020
    char unk028[8];
    _RTL_SRWLOCK_STUB tLock;            // 0x030
    char unk038[0x4D8 - 0x38];
    bool bPending;                      // 0x4D8

    Error_1409D5910 UpdateSwapChain(SwapChain_1409D0D30* pSwapChain, const SwapChainDesc_1409D0D30* pDesc);
};

// pm_dx11::Device::UpdateSwapChain: hands the change to the DXGI side, with what to do before the buffers go and after.
// 0x00000001409D0D30
Error_1409D5910 Device_1409D0D30::UpdateSwapChain(SwapChain_1409D0D30* pSwapChain, const SwapChainDesc_1409D0D30* pDesc)
{
    if (bPending)
        ((Worker_00000001409D43A0*)this)->WaitAll();
    Lock_1409D0D30 tGuard(&tLock);
    AfterFunction_1409D0D30 tAfter(AfterCaptures_1409D0D30{ this, pSwapChain, *pDesc });
    BeforeFunction_1409D0D30 tBefore(BeforeCallable_1409D0D30(this, pSwapChain));
    return pApi->pDxgi->sub_00000001409A6160((DxgiSwapChain_1409D0D30*)&pSwapChain->tDxgi, pDesc, tBefore, tAfter);
}
