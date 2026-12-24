#include <intrin.h>
#include <new>

struct Allocator_1409CDF70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BA920() {}
    ErrorInfo_00000001409BA920(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_1409CDF70
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct ComPtr_1409CDF70
{
    IUnknown_1409CDF70* p;                      // 0x00

    ComPtr_1409CDF70() {}
    ~ComPtr_1409CDF70()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct CmdPool_1409CDF70
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ComPtr_1409CDF70 pAllocator;                // 0x08

    CmdPool_1409CDF70() = default;
};
struct CmdPoolDesc_1409CDF70
{
    char pad00[8];
    unsigned int nQueue;                        // 0x08
};
struct SamplerDesc_1409D5910;
struct ID3D11SamplerState_1409D5910;
struct Error_1409D5910
{
    char nCode;                                 // 0x00
    char nCategory;                             // 0x01
    long hResult;                               // 0x04
};
struct Device_1409D5910
{
    Error_1409D5910 CreateSampler(const SamplerDesc_1409D5910& rDesc, ID3D11SamplerState_1409D5910** ppState);   // 0x00000001409D5910
};

struct Device_00000001409BA920
{
    char pad00[0x10];
    Allocator_1409CDF70* pAllocator;            // 0x10

    ErrorInfo_00000001409BA920 sub_00000001409CDF70(const CmdPoolDesc_1409CDF70* pDesc, CmdPool_1409CDF70** ppPool);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409CDF70
{
    F tFunc;
    bool bActive;

    Guard_1409CDF70(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409CDF70()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// Makes an object with the next id and the D3D12 object behind it; on failure passes the error on and frees it.
// 0x00000001409CDF70
ErrorInfo_00000001409BA920 Device_00000001409BA920::sub_00000001409CDF70(const CmdPoolDesc_1409CDF70* pDesc, CmdPool_1409CDF70** ppPool)
{
    CmdPool_1409CDF70* pNew = new (pAllocator->Allocate(sizeof(CmdPool_1409CDF70), 8)) CmdPool_1409CDF70();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~CmdPool_1409CDF70();
            pAllocator->Free(pNew);
        }
    };
    Guard_1409CDF70<decltype(tClean)> tGuard(tClean);
    Error_1409D5910 tInfo = ((Device_1409D5910*)this)->CreateSampler(*(const SamplerDesc_1409D5910*)pDesc, (ID3D11SamplerState_1409D5910**)&pNew->pAllocator.p);
    if (tInfo.nCode)
        return *(ErrorInfo_00000001409BA920*)&tInfo;
    *ppPool = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BA920(0, 0, 0);
}
