#include <intrin.h>
#include <new>

struct Allocator_1409B2060
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BE600() {}
    ErrorInfo_00000001409BE600(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_1409B2060
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern const char g_0000000141678CD8[];   // 0x0000000141678CD8
extern const char g_00000001416799B8[];   // 0x00000001416799B8
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct ComPtr_1409B2060
{
    IUnknown_1409B2060* p;                      // 0x00

    ComPtr_1409B2060() : p(nullptr) {}
    ~ComPtr_1409B2060()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct GpuFence_1409B2060
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    ComPtr_1409B2060 pFence;                    // 0x08
    ComPtr_1409B2060 pFence1;                   // 0x10

    GpuFence_1409B2060() = default;
};
struct ID3D12Device_1409B2060;
struct ID3D12DeviceVtbl_1409B2060
{
    void* aSlots[0x24];
    int (*CreateFence)(ID3D12Device_1409B2060* pThis, unsigned long long nValue, int nFlags, const void* pId, void** ppFence);   // 0x120
};
struct ID3D12Device_1409B2060
{
    const ID3D12DeviceVtbl_1409B2060* pVtbl;
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B2060* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B2060* pDevice;            // 0x68

    ErrorInfo_00000001409BE600 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 CreateGpuFence(void* pUnused, GpuFence_1409B2060** ppFence);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B2060
{
    F tFunc;
    bool bActive;

    Guard_1409B2060(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B2060()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateGpuFence: makes a fence object and the D3D12 fence behind it.
// 0x00000001409B2060
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateGpuFence(void* pUnused, GpuFence_1409B2060** ppFence)
{
    GpuFence_1409B2060* pNew = new (pAllocator->Allocate(sizeof(GpuFence_1409B2060), 8)) GpuFence_1409B2060();
    auto tClean = [&]
    {
        if (pNew)
        {
            pNew->~GpuFence_1409B2060();
            pAllocator->Free(pNew);
        }
    };
    Guard_1409B2060<decltype(tClean)> tGuard(tClean);
    int hResult = pDevice->pVtbl->CreateFence(pDevice, 0, 0, g_0000000141678CD8, (void**)&pNew->pFence.p);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateGpuFence", sub_00000001409AF6D0(hResult), "CreateFence Failed");
    pNew->pFence.p->QueryInterface(g_00000001416799B8, (void**)&pNew->pFence1.p);
    *ppFence = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
