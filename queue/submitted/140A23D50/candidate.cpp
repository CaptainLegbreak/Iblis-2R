#include <intrin.h>
#include <new>

struct Allocator_140A23D50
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
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct Pool_140A17350;
struct Block_140A17350
{
    long long nIndex;                           // 0x00
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
Block_140A17350* sub_0000000140A16F60(Pool_140A17350* pPool, long long nCount, unsigned int nAlignment, const char* szName);   // 0x0000000140A16F60
// iblis: differs it hands back the block it took, and the pool, count and alignment are known here
void sub_0000000140A17350(Pool_140A17350* pPool, Block_140A17350* pBlock);   // 0x0000000140A17350
struct Pool_140A20A20;
void sub_0000000140A20E90(Pool_140A20A20* pThis);   // 0x0000000140A20E90

struct Descriptor_140A23D50
{
    unsigned long long nHandle;                 // 0x00
    Block_140A17350* pBlock;                    // 0x08
};
struct DescriptorHeap_140A23D50
{
    char pad00[0xB8];
    unsigned long long nBase;                   // 0xB8
    char padC0[0xF8 - 0xC0];
    unsigned int nIncrement;                    // 0xF8

    Block_140A17350* AllocBlock() { return sub_0000000140A16F60((Pool_140A17350*)this, 1, 1, g_00000001415F6C40); }
    bool Alloc(Descriptor_140A23D50& t)
    {
        Block_140A17350* p = AllocBlock();
        if (!p)
        {
            sub_0000000140A20E90((Pool_140A20A20*)this);
            p = AllocBlock();
            if (!p)
                return false;
        }
        t.nHandle = nBase + p->nIndex * nIncrement;
        t.pBlock = p;
        return true;
    }
    void Free(Descriptor_140A23D50& t) { sub_0000000140A17350((Pool_140A17350*)this, t.pBlock); }
};
struct Resource_140A23D50
{
    char pad00[0x10];
    unsigned long long nAddress;                // 0x10
    char pad18[0x60 - 0x18];
    void* p60;                                  // 0x60
};
struct ConstantBufferView_140A23D50
{
    long nId = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    Descriptor_140A23D50 tDescriptor = {};      // 0x08
    unsigned long long nAddress = 0;            // 0x18
    int n20;                                    // 0x20
    void* p28 = nullptr;                        // 0x28

    ConstantBufferView_140A23D50() = default;
};
struct ConstantBufferViewDesc_140A23D50
{
    Resource_140A23D50* pBuffer;                // 0x00
    unsigned int nOffset;                       // 0x08
    unsigned int nSize;                         // 0x0C
};
struct D3D12ConstantBufferView_140A23D50
{
    unsigned long long BufferLocation;          // 0x00
    unsigned int SizeInBytes;                   // 0x08
};

struct ID3D12Device_140A23D50;
struct ID3D12DeviceVtbl_140A23D50
{
    void* aSlots[17];
    void (*CreateConstantBufferView)(ID3D12Device_140A23D50* pThis, const D3D12ConstantBufferView_140A23D50* pDesc, unsigned long long nHandle);   // 0x88
};
struct ID3D12Device_140A23D50
{
    const ID3D12DeviceVtbl_140A23D50* pVtbl;
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A23D50* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A23D50* pDevice;            // 0x68
    char pad70[0x8D8 - 0x70];
    DescriptorHeap_140A23D50 tViews;            // 0x8D8

    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreateConstantBufferView(const ConstantBufferViewDesc_140A23D50* pDesc, ConstantBufferView_140A23D50** ppView);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A23D50
{
    F tFunc;
    bool bActive;

    Guard_140A23D50(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A23D50()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateConstantBufferView: takes a descriptor and points it at a part of the buffer.
// 0x0000000140A23D50
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateConstantBufferView(const ConstantBufferViewDesc_140A23D50* pDesc, ConstantBufferView_140A23D50** ppView)
{
    ConstantBufferView_140A23D50* pNew = new (pAllocator->Allocate(sizeof(ConstantBufferView_140A23D50), 8)) ConstantBufferView_140A23D50();
    auto tClean = [&]
    {
        if (pNew)
        {
            tViews.Free(pNew->tDescriptor);
            pAllocator->Free(pNew);
        }
    };
    Guard_140A23D50<decltype(tClean)> tGuard(tClean);
    if (!tViews.Alloc(pNew->tDescriptor))
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateConstantBufferView", ErrorInfo_0000000140A31210(2, 0, 0), "AllocDescriptors Failed");
    D3D12ConstantBufferView_140A23D50 tView = {};
    if (Resource_140A23D50* pBuffer = pDesc->pBuffer)
    {
        pNew->nAddress = pBuffer->nAddress + pDesc->nOffset;
        tView.SizeInBytes = pDesc->nSize;
        tView.BufferLocation = pBuffer->nAddress + pDesc->nOffset;
        pNew->p28 = pBuffer->p60;
    }
    pDevice->pVtbl->CreateConstantBufferView(pDevice, &tView, pNew->tDescriptor.nHandle);
    *ppView = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
