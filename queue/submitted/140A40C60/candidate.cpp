#include <intrin.h>
#include <new>

struct Allocator_140A40C60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_0000000140A2D530
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A2D530() {}
    ErrorInfo_0000000140A2D530(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_140A40C60
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct ComPtr_140A40C60
{
    IUnknown_140A40C60* p;                      // 0x00

    ComPtr_140A40C60() {}
    ~ComPtr_140A40C60()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct CmdPool_140A40C60
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    ComPtr_140A40C60 pAllocator;                // 0x08

    CmdPool_140A40C60() = default;
};
struct CmdPoolDesc_140A40C60
{
    char pad00[8];
    unsigned int nQueue;                        // 0x08
};
struct SamplerDesc_140A48600;
struct ID3D11SamplerState_140A48600;
struct Error_140A48600
{
    char nCode;                                 // 0x00
    char nCategory;                             // 0x01
    long hResult;                               // 0x04
};
struct Device_140A48600
{
    Error_140A48600 CreateSampler(const SamplerDesc_140A48600& rDesc, ID3D11SamplerState_140A48600** ppState);   // 0x0000000140A48600
};

struct Device_0000000140A2D530
{
    char pad00[0x10];
    Allocator_140A40C60* pAllocator;            // 0x10

    ErrorInfo_0000000140A2D530 sub_0000000140A40C60(const CmdPoolDesc_140A40C60* pDesc, CmdPool_140A40C60** ppPool);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A40C60
{
    F tFunc;
    bool bActive;

    Guard_140A40C60(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A40C60()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// Makes an object with the next id and the D3D12 object behind it; on failure passes the error on and frees it.
// 0x0000000140A40C60
ErrorInfo_0000000140A2D530 Device_0000000140A2D530::sub_0000000140A40C60(const CmdPoolDesc_140A40C60* pDesc, CmdPool_140A40C60** ppPool)
{
    CmdPool_140A40C60* pNew = new (pAllocator->Allocate(sizeof(CmdPool_140A40C60), 8)) CmdPool_140A40C60();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~CmdPool_140A40C60();
            pAllocator->Free(pNew);
        }
    };
    Guard_140A40C60<decltype(tClean)> tGuard(tClean);
    Error_140A48600 tInfo = ((Device_140A48600*)this)->CreateSampler(*(const SamplerDesc_140A48600*)pDesc, (ID3D11SamplerState_140A48600**)&pNew->pAllocator.p);
    if (tInfo.nCode)
        return *(ErrorInfo_0000000140A2D530*)&tInfo;
    *ppPool = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A2D530(0, 0, 0);
}
