#include <intrin.h>
#include <new>

struct Allocator_1409B1140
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
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct Pool_1409A4740;
struct Block_1409A4740
{
    long long nIndex;                           // 0x00
};
Block_1409A4740* sub_00000001409A4350(Pool_1409A4740* pPool, long long nCount, unsigned int nAlignment, const char* szName);   // 0x00000001409A4350
// iblis: differs it hands back the block it took, and the pool, count and alignment are known here
void sub_00000001409A4740(Pool_1409A4740* pPool, Block_1409A4740* pBlock);   // 0x00000001409A4740
struct Pool_1409ADE10;
void sub_00000001409AE280(Pool_1409ADE10* pThis);   // 0x00000001409AE280

struct Descriptor_1409B1140
{
    unsigned long long nHandle;                 // 0x00
    Block_1409A4740* pBlock;                    // 0x08
};
struct DescriptorHeap_1409B1140
{
    char pad00[0xB8];
    unsigned long long nBase;                   // 0xB8
    char padC0[0xF8 - 0xC0];
    unsigned int nIncrement;                    // 0xF8

    Block_1409A4740* AllocBlock() { return sub_00000001409A4350((Pool_1409A4740*)this, 1, 1, ""); }
    bool Alloc(Descriptor_1409B1140& t)
    {
        Block_1409A4740* p = AllocBlock();
        if (!p)
        {
            sub_00000001409AE280((Pool_1409ADE10*)this);
            p = AllocBlock();
            if (!p)
                return false;
        }
        t.nHandle = nBase + p->nIndex * nIncrement;
        t.pBlock = p;
        return true;
    }
    void Free(Descriptor_1409B1140& t) { sub_00000001409A4740((Pool_1409A4740*)this, t.pBlock); }
};
struct Resource_1409B1140
{
    char pad00[0x10];
    unsigned long long nAddress;                // 0x10
    char pad18[0x60 - 0x18];
    void* p60;                                  // 0x60
};
struct ConstantBufferView_1409B1140
{
    long nId = _InterlockedIncrement(&g_0000000141C1DD88);   // 0x00
    Descriptor_1409B1140 tDescriptor = {};      // 0x08
    unsigned long long nAddress = 0;            // 0x18
    int n20;                                    // 0x20
    void* p28 = nullptr;                        // 0x28

    ConstantBufferView_1409B1140() = default;
};
struct ConstantBufferViewDesc_1409B1140
{
    Resource_1409B1140* pBuffer;                // 0x00
    unsigned int nOffset;                       // 0x08
    unsigned int nSize;                         // 0x0C
};
struct D3D12ConstantBufferView_1409B1140
{
    unsigned long long BufferLocation;          // 0x00
    unsigned int SizeInBytes;                   // 0x08
};

struct ID3D12Device_1409B1140;
struct ID3D12DeviceVtbl_1409B1140
{
    void* aSlots[17];
    void (*CreateConstantBufferView)(ID3D12Device_1409B1140* pThis, const D3D12ConstantBufferView_1409B1140* pDesc, unsigned long long nHandle);   // 0x88
};
struct ID3D12Device_1409B1140
{
    const ID3D12DeviceVtbl_1409B1140* pVtbl;
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B1140* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B1140* pDevice;            // 0x68
    char pad70[0x8D8 - 0x70];
    DescriptorHeap_1409B1140 tViews;            // 0x8D8

    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 CreateConstantBufferView(const ConstantBufferViewDesc_1409B1140* pDesc, ConstantBufferView_1409B1140** ppView);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B1140
{
    F tFunc;
    bool bActive;

    Guard_1409B1140(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B1140()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateConstantBufferView: takes a descriptor and points it at a part of the buffer.
// 0x00000001409B1140
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateConstantBufferView(const ConstantBufferViewDesc_1409B1140* pDesc, ConstantBufferView_1409B1140** ppView)
{
    ConstantBufferView_1409B1140* pNew = new (pAllocator->Allocate(sizeof(ConstantBufferView_1409B1140), 8)) ConstantBufferView_1409B1140();
    auto tClean = [&]
    {
        if (pNew)
        {
            tViews.Free(pNew->tDescriptor);
            pAllocator->Free(pNew);
        }
    };
    Guard_1409B1140<decltype(tClean)> tGuard(tClean);
    if (!tViews.Alloc(pNew->tDescriptor))
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateConstantBufferView", ErrorInfo_00000001409BE600(2, 0, 0), "AllocDescriptors Failed");
    D3D12ConstantBufferView_1409B1140 tView = {};
    if (Resource_1409B1140* pBuffer = pDesc->pBuffer)
    {
        pNew->nAddress = pBuffer->nAddress + pDesc->nOffset;
        tView.SizeInBytes = pDesc->nSize;
        tView.BufferLocation = pBuffer->nAddress + pDesc->nOffset;
        pNew->p28 = pBuffer->p60;
    }
    pDevice->pVtbl->CreateConstantBufferView(pDevice, &tView, pNew->tDescriptor.nHandle);
    *ppView = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
