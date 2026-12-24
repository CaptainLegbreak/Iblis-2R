#include <intrin.h>
#include <new>

struct Allocator_1409B17F0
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
struct IUnknown_1409B17F0
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct ComPtr_1409B17F0
{
    IUnknown_1409B17F0* p;                      // 0x00

    ComPtr_1409B17F0() : p(nullptr) {}
    ~ComPtr_1409B17F0()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct CmdPool_1409B17F0
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ComPtr_1409B17F0 pAllocator;                // 0x08

    CmdPool_1409B17F0() = default;
};
struct CmdPoolDesc_1409B17F0
{
    char pad00[8];
    unsigned int nQueue;                        // 0x08
};
extern const int g_000000014158E958[];   // 0x000000014158E958
extern const char g_00000001416799A8[];   // 0x00000001416799A8
struct ID3D12Device_1409B17F0;
struct ID3D12DeviceVtbl_1409B17F0
{
    void* aSlots[9];
    int (*CreateCommandAllocator)(ID3D12Device_1409B17F0* pThis, int nType, const void* pId, void** ppAllocator);   // 0x48
};
struct ID3D12Device_1409B17F0
{
    const ID3D12DeviceVtbl_1409B17F0* pVtbl;
};

struct Device_00000001409BA920
{
    char pad00[0x10];
    Allocator_1409B17F0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B17F0* pDevice;            // 0x68

    ErrorInfo_00000001409BA920 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    ErrorInfo_00000001409BA920 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BA920 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BA920 CreateCmdPool(const CmdPoolDesc_1409B17F0* pDesc, CmdPool_1409B17F0** ppPool);
};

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

// pm_dx12::Device::CreateCmdPool: makes a pool with the next id and a D3D12 command allocator for the queue type;
// on failure reports it and frees the pool.
// 0x00000001409B17F0
ErrorInfo_00000001409BA920 Device_00000001409BA920::CreateCmdPool(const CmdPoolDesc_1409B17F0* pDesc, CmdPool_1409B17F0** ppPool)
{
    CmdPool_1409B17F0* pNew = new (pAllocator->Allocate(sizeof(CmdPool_1409B17F0), 8)) CmdPool_1409B17F0();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~CmdPool_1409B17F0();
            pAllocator->Free(pNew);
        }
    };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    int hResult = pDevice->pVtbl->CreateCommandAllocator(pDevice, g_000000014158E958[pDesc->nQueue], g_00000001416799A8, (void**)&pNew->pAllocator.p);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateCmdPool", sub_00000001409AF6D0(hResult), "CreateCommandAllocator Failed");
    *ppPool = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BA920(0, 0, 0);
}
