#include <intrin.h>
#include <new>

struct Allocator_1409B0ED0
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

struct Descriptor_1409B0ED0
{
    unsigned long long nHandle;                 // 0x00
    Block_1409A4740* pBlock;                    // 0x08
};
struct DescriptorHeap_1409B0ED0
{
    char pad00[0xB8];
    unsigned long long nBase;                   // 0xB8
    char padC0[0xF8 - 0xC0];
    unsigned int nIncrement;                    // 0xF8

    Block_1409A4740* AllocBlock() { return sub_00000001409A4350((Pool_1409A4740*)this, 1, 1, ""); }
    bool Alloc(Descriptor_1409B0ED0& t)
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
    void Free(Descriptor_1409B0ED0& t) { sub_00000001409A4740((Pool_1409A4740*)this, t.pBlock); }
};
inline int NextId_1409B0ED0()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}
struct Buffer_1409B0ED0
{
    int nId;                                    // 0x00
    void* pResource;                            // 0x08
    unsigned long long nAddress;                // 0x10
    unsigned int nKind : 2;                     // 0x18
    unsigned int nUses : 14;
    unsigned int bFlag : 1;
    unsigned int nStride : 12;
    unsigned int nSize;                         // 0x1C
    char pad20[0x60 - 0x20];
    void* pManaged;                             // 0x60
};
struct BufferView_1409B0ED0
{
    int nId = NextId_1409B0ED0();               // 0x00
    Descriptor_1409B0ED0 tDescriptor = {};      // 0x08
    unsigned long long n18;                     // 0x18
    void* pManaged = nullptr;                   // 0x20

    BufferView_1409B0ED0() = default;
};
struct BufferViewDesc_1409B0ED0
{
    Buffer_1409B0ED0* pBuffer;                  // 0x00
    unsigned char nKind;                        // 0x08
    unsigned int nOffset;                       // 0x0C
    unsigned int nSize;                         // 0x10
    unsigned char nFormat;                      // 0x14
};
struct ShaderResourceViewDesc_1409B0ED0
{
    int nFormat;                                // 0x00
    int nDimension;                             // 0x04
    unsigned int nMapping;                      // 0x08
    union
    {
        struct
        {
            unsigned long long nFirst;          // 0x10
            unsigned int nCount;                // 0x18
            unsigned int nStride;               // 0x1C
            int nFlags;                         // 0x20
        } tBuffer;
        unsigned long long nLocation;           // 0x10
    };
};
extern const unsigned int g_000000014158EB30[];   // 0x000000014158EB30

struct ID3D12Device_1409B0ED0;
struct ID3D12DeviceVtbl_1409B0ED0
{
    void* aSlots[18];
    void (*CreateShaderResourceView)(ID3D12Device_1409B0ED0* pThis, void* pResource, const ShaderResourceViewDesc_1409B0ED0* pDesc, unsigned long long nHandle);   // 0x90
};
struct ID3D12Device_1409B0ED0
{
    const ID3D12DeviceVtbl_1409B0ED0* pVtbl;
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B0ED0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B0ED0* pDevice;            // 0x68
    char pad70[0x8D8 - 0x70];
    DescriptorHeap_1409B0ED0 tViews;            // 0x8D8

    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 CreateBufferView(const BufferViewDesc_1409B0ED0* pDesc, BufferView_1409B0ED0** ppView);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B0ED0
{
    F tFunc;
    bool bActive;

    Guard_1409B0ED0(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B0ED0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateBufferView: a shader view of a buffer, raw, structured, typed or as an acceleration structure.
// 0x00000001409B0ED0
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateBufferView(const BufferViewDesc_1409B0ED0* pDesc, BufferView_1409B0ED0** ppView)
{
    Buffer_1409B0ED0* pBuffer = pDesc->pBuffer;
    BufferView_1409B0ED0* pNew = new (pAllocator->Allocate(sizeof(BufferView_1409B0ED0), 8)) BufferView_1409B0ED0();
    auto tClean = [&]
    {
        if (pNew)
        {
            tViews.Free(pNew->tDescriptor);
            pAllocator->Free(pNew);
        }
    };
    Guard_1409B0ED0<decltype(tClean)> tGuard(tClean);
    void* pResource = pBuffer ? pBuffer->pResource : nullptr;
    unsigned int nStride = pBuffer ? pBuffer->nStride : 0;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (pDesc->nOffset) { _ReadWriteBarrier(); }

    if (!tViews.Alloc(pNew->tDescriptor))
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateBufferView", ErrorInfo_00000001409BE600(2, 0, 0), "AllocDescriptors Failed");
    ShaderResourceViewDesc_1409B0ED0 tView;
    tView.nMapping = 0x1688;
    switch (pDesc->nKind)
    {
    case 0:
        tView.nFormat = 0x27;
        tView.nDimension = 1;
        tView.tBuffer.nFirst = pDesc->nOffset / 4;
        tView.tBuffer.nCount = pDesc->nSize / 4;
        tView.tBuffer.nStride = 0;
        tView.tBuffer.nFlags = 1;
        break;
    case 1:
        tView.nFormat = 0;
        tView.nDimension = 1;
        tView.tBuffer.nFirst = pDesc->nOffset;
        tView.tBuffer.nCount = pDesc->nSize;
        tView.tBuffer.nStride = nStride;
        tView.tBuffer.nFlags = 0;
        break;
    case 2:
        tView.nFormat = g_000000014158EB30[pDesc->nFormat];
        tView.nDimension = 1;
        tView.tBuffer.nFirst = pDesc->nOffset;
        tView.tBuffer.nCount = pDesc->nSize;
        tView.tBuffer.nStride = 0;
        tView.tBuffer.nFlags = 0;
        break;
    case 3:
        tView.nFormat = 0;
        tView.nDimension = 0xB;
        tView.nLocation = pBuffer ? pBuffer->nAddress + pDesc->nOffset : 0;
        pResource = nullptr;
        break;
    }
    pDevice->pVtbl->CreateShaderResourceView(pDevice, pResource, &tView, pNew->tDescriptor.nHandle);
    if (pBuffer)
        pNew->pManaged = pBuffer->pManaged;
    *ppView = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
