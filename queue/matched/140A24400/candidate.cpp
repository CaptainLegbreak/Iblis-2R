#include <intrin.h>
#include <new>

struct Allocator_140A24400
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
struct IUnknown_140A24400
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct ComPtr_140A24400
{
    IUnknown_140A24400* p;                      // 0x00

    ComPtr_140A24400() : p(nullptr) {}
    ~ComPtr_140A24400()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct CmdPool_140A24400
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    ComPtr_140A24400 pAllocator;                // 0x08

    CmdPool_140A24400() = default;
};
struct CmdPoolDesc_140A24400
{
    char pad00[8];
    unsigned int nQueue;                        // 0x08
};
extern const int g_0000000141670710[];   // 0x0000000141670710
extern const char g_0000000141766680[];   // 0x0000000141766680
struct ID3D12Device_140A24400;
struct ID3D12DeviceVtbl_140A24400
{
    void* aSlots[9];
    int (*CreateCommandAllocator)(ID3D12Device_140A24400* pThis, int nType, const void* pId, void** ppAllocator);   // 0x48
};
struct ID3D12Device_140A24400
{
    const ID3D12DeviceVtbl_140A24400* pVtbl;
};

struct Device_0000000140A2D530
{
    char pad00[0x10];
    Allocator_140A24400* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A24400* pDevice;            // 0x68

    ErrorInfo_0000000140A2D530 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A2D530 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2D530 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A2D530 CreateCmdPool(const CmdPoolDesc_140A24400* pDesc, CmdPool_140A24400** ppPool);
};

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

// pm_dx12::Device::CreateCmdPool: makes a pool with the next id and a D3D12 command allocator for the queue type;
// on failure reports it and frees the pool.
// 0x0000000140A24400
ErrorInfo_0000000140A2D530 Device_0000000140A2D530::CreateCmdPool(const CmdPoolDesc_140A24400* pDesc, CmdPool_140A24400** ppPool)
{
    CmdPool_140A24400* pNew = new (pAllocator->Allocate(sizeof(CmdPool_140A24400), 8)) CmdPool_140A24400();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~CmdPool_140A24400();
            pAllocator->Free(pNew);
        }
    };
    Guard_140A24400<decltype(tClean)> tGuard(tClean);
    int hResult = pDevice->pVtbl->CreateCommandAllocator(pDevice, g_0000000141670710[pDesc->nQueue], g_0000000141766680, (void**)&pNew->pAllocator.p);
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateCmdPool", sub_0000000140A222E0(hResult), "CreateCommandAllocator Failed");
    *ppPool = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A2D530(0, 0, 0);
}
