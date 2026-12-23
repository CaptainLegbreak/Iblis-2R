#include <intrin.h>
#include <new>

struct Allocator_140A23AE0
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

struct Descriptor_140A23AE0
{
    unsigned long long nHandle;                 // 0x00
    Block_140A17350* pBlock;                    // 0x08
};
struct DescriptorHeap_140A23AE0
{
    char pad00[0xB8];
    unsigned long long nBase;                   // 0xB8
    char padC0[0xF8 - 0xC0];
    unsigned int nIncrement;                    // 0xF8

    Block_140A17350* AllocBlock() { return sub_0000000140A16F60((Pool_140A17350*)this, 1, 1, g_00000001415F6C40); }
    bool Alloc(Descriptor_140A23AE0& t)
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
    void Free(Descriptor_140A23AE0& t) { sub_0000000140A17350((Pool_140A17350*)this, t.pBlock); }
};
inline int NextId_140A23AE0()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141D0B0CC, 1);
    return nOld + 1;
}
struct Buffer_140A23AE0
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
struct BufferView_140A23AE0
{
    int nId = NextId_140A23AE0();               // 0x00
    Descriptor_140A23AE0 tDescriptor = {};      // 0x08
    unsigned long long n18;                     // 0x18
    void* pManaged = nullptr;                   // 0x20

    BufferView_140A23AE0() = default;
};
struct BufferViewDesc_140A23AE0
{
    Buffer_140A23AE0* pBuffer;                  // 0x00
    unsigned char nKind;                        // 0x08
    unsigned int nOffset;                       // 0x0C
    unsigned int nSize;                         // 0x10
    unsigned char nFormat;                      // 0x14
};
struct ShaderResourceViewDesc_140A23AE0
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
extern const unsigned int g_00000001416708E0[];   // 0x00000001416708E0

struct ID3D12Device_140A23AE0;
struct ID3D12DeviceVtbl_140A23AE0
{
    void* aSlots[18];
    void (*CreateShaderResourceView)(ID3D12Device_140A23AE0* pThis, void* pResource, const ShaderResourceViewDesc_140A23AE0* pDesc, unsigned long long nHandle);   // 0x90
};
struct ID3D12Device_140A23AE0
{
    const ID3D12DeviceVtbl_140A23AE0* pVtbl;
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A23AE0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A23AE0* pDevice;            // 0x68
    char pad70[0x8D8 - 0x70];
    DescriptorHeap_140A23AE0 tViews;            // 0x8D8

    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreateBufferView(const BufferViewDesc_140A23AE0* pDesc, BufferView_140A23AE0** ppView);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A23AE0
{
    F tFunc;
    bool bActive;

    Guard_140A23AE0(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A23AE0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateBufferView: a shader view of a buffer, raw, structured, typed or as an acceleration structure.
// 0x0000000140A23AE0
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateBufferView(const BufferViewDesc_140A23AE0* pDesc, BufferView_140A23AE0** ppView)
{
    Buffer_140A23AE0* pBuffer = pDesc->pBuffer;
    BufferView_140A23AE0* pNew = new (pAllocator->Allocate(sizeof(BufferView_140A23AE0), 8)) BufferView_140A23AE0();
    auto tClean = [&]
    {
        if (pNew)
        {
            tViews.Free(pNew->tDescriptor);
            pAllocator->Free(pNew);
        }
    };
    Guard_140A23AE0<decltype(tClean)> tGuard(tClean);
    void* pResource = pBuffer ? pBuffer->pResource : nullptr;
    unsigned int nStride = pBuffer ? pBuffer->nStride : 0;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (pDesc->nOffset) { _ReadWriteBarrier(); }

    if (!tViews.Alloc(pNew->tDescriptor))
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateBufferView", ErrorInfo_0000000140A31210(2, 0, 0), "AllocDescriptors Failed");
    ShaderResourceViewDesc_140A23AE0 tView;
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
        tView.nFormat = g_00000001416708E0[pDesc->nFormat];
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
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
