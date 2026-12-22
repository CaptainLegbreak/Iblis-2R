#include <intrin.h>
#include <new>

struct Allocator_140A24C70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A31210() {}
    ErrorInfo_0000000140A31210(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_140A24C70
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern const char g_0000000141765EF8[];   // 0x0000000141765EF8
extern const char g_0000000141766DC0[];   // 0x0000000141766DC0
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct ComPtr_140A24C70
{
    IUnknown_140A24C70* p;                      // 0x00

    ComPtr_140A24C70() : p(nullptr) {}
    ~ComPtr_140A24C70()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct GpuFence_140A24C70
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    ComPtr_140A24C70 pFence;                    // 0x08
    ComPtr_140A24C70 pFence1;                   // 0x10

    GpuFence_140A24C70() = default;
};
struct ID3D12Device_140A24C70;
struct ID3D12DeviceVtbl_140A24C70
{
    void* aSlots[0x24];
    int (*CreateFence)(ID3D12Device_140A24C70* pThis, unsigned long long nValue, int nFlags, const void* pId, void** ppFence);   // 0x120
};
struct ID3D12Device_140A24C70
{
    const ID3D12DeviceVtbl_140A24C70* pVtbl;
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A24C70* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A24C70* pDevice;            // 0x68

    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreateGpuFence(void* pUnused, GpuFence_140A24C70** ppFence);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A24C70
{
    F tFunc;
    bool bActive;

    Guard_140A24C70(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A24C70()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateGpuFence: makes a fence object and the D3D12 fence behind it.
// 0x0000000140A24C70
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateGpuFence(void* pUnused, GpuFence_140A24C70** ppFence)
{
    GpuFence_140A24C70* pNew = new (pAllocator->Allocate(sizeof(GpuFence_140A24C70), 8)) GpuFence_140A24C70();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~GpuFence_140A24C70();
            pAllocator->Free(pNew);
        }
    };
    Guard_140A24C70<decltype(tClean)> tGuard(tClean);
    int hResult = pDevice->pVtbl->CreateFence(pDevice, 0, 0, g_0000000141765EF8, (void**)&pNew->pFence.p);
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateGpuFence", sub_0000000140A222E0(hResult), "CreateFence Failed");
    pNew->pFence.p->QueryInterface(g_0000000141766DC0, (void**)&pNew->pFence1.p);
    *ppFence = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
