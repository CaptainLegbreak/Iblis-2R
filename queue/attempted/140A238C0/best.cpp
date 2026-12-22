#include <string.h>

struct Allocator_140A238C0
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
struct IUnknown_140A238C0
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ComPtr_140A238C0
{
    IUnknown_140A238C0* p;                      // 0x00

    ComPtr_140A238C0() : p(nullptr) {}
    ~ComPtr_140A238C0()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
struct Owner_A1F280;
struct Item_A1F280;
void sub_0000000140A1F280(Owner_A1F280* owner, Item_A1F280* item);   // 0x0000000140A1F280
struct Pool_140A1F350;
struct Block_140A1F350;
void sub_0000000140A1F350(Pool_140A1F350* pPool, Block_140A1F350* pBlock);   // 0x0000000140A1F350

// An object whose residency is managed.
struct ManagedObject_140A238C0
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
    char pad10[0x40 - 0x10];
};
struct ResidencyManager_140A238C0
{
    char pad00[0x170];

    void Begin(ManagedObject_140A238C0* p) { sub_0000000140A1F280((Owner_A1F280*)this, (Item_A1F280*)p); }
    void End(ManagedObject_140A238C0* p) { sub_0000000140A1F350((Pool_140A1F350*)this, (Block_140A1F350*)p); }
};
struct Allocator_0000000140A369E0;
struct Entry_0000000140A369E0;
Entry_0000000140A369E0* sub_0000000140A369E0(Allocator_0000000140A369E0* pAllocator);   // 0x0000000140A369E0

struct Heap_140A238C0
{
    int nId;                                    // 0x00
    void* pHeap;                                // 0x08
    char pad10[0x20 - 0x10];
    ManagedObject_140A238C0 tManaged;           // 0x20
};
struct HeapPlace_140A238C0
{
    Heap_140A238C0* pHeap;                      // 0x00
    unsigned long long nOffset;                 // 0x08
};
struct IResource_140A238C0 : IUnknown_140A238C0
{
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10();
    virtual unsigned long long GetGPUVirtualAddress();   // 0x58
};
struct BufferDesc_140A238C0
{
    unsigned char nKind;                        // 0x00
    unsigned int nUses;                         // 0x04
    unsigned int nFlag;                         // 0x08
    unsigned int nSize;                         // 0x0C
    unsigned int nStride;                       // 0x10
};
struct Buffer_140A238C0
{
    int nId;                                    // 0x00
    IResource_140A238C0* pResource;             // 0x08
    unsigned long long nAddress;                // 0x10
    unsigned int nKind : 2;                     // 0x18
    unsigned int nUses : 14;
    unsigned int nFlag : 1;
    unsigned int nStride : 12;
    unsigned int nSize;                         // 0x1C
    ManagedObject_140A238C0 tManaged;           // 0x20
    ManagedObject_140A238C0* pManaged;          // 0x60
};
struct SampleDesc_140A238C0
{
    unsigned int nCount;
    unsigned int nQuality;
};
struct ResourceDesc_140A238C0
{
    int nDimension;                             // 0x00
    unsigned long long nAlignment;              // 0x08
    unsigned long long nWidth;                  // 0x10
    unsigned int nHeight;                       // 0x18
    unsigned short nDepth;                      // 0x1C
    unsigned short nMips;                       // 0x1E
    int nFormat;                                // 0x20
    SampleDesc_140A238C0 tSample;               // 0x24
    int nLayout;                                // 0x2C
    int nFlags;                                 // 0x30
};
inline bool Failed_140A238C0(const ErrorInfo_0000000140A31210& t) { return t.nKind != 0; }
struct D3DResourceDesc_140A238C0 : ResourceDesc_140A238C0
{
    D3DResourceDesc_140A238C0(int d, unsigned long long a, unsigned long long w, unsigned int h, unsigned short z, unsigned short m, int f, unsigned int c, unsigned int q, int l, int g)
    {
        nDimension = d;
        nAlignment = a;
        nWidth = w;
        nHeight = h;
        nDepth = z;
        nMips = m;
        nFormat = f;
        tSample.nCount = c;
        tSample.nQuality = q;
        nLayout = l;
        nFlags = g;
    }
    static D3DResourceDesc_140A238C0 Buffer(unsigned long long nSize, int nFlags = 0) { return D3DResourceDesc_140A238C0(1, 0, nSize, 1, 1, 1, 0, 1, 0, 1, nFlags); }
};
extern const int g_0000000141670840[];   // 0x0000000141670840
extern const char g_0000000141766250[];   // 0x0000000141766250

struct ID3D12Device_140A238C0;
struct ID3D12DeviceVtbl_140A238C0
{
    void* aSlots[29];
    int (*CreatePlacedResource)(ID3D12Device_140A238C0* pThis, void* pHeap, unsigned long long nOffset, const ResourceDesc_140A238C0* pDesc, int nState, const void* pClear, const void* pId, void** ppResource);   // 0xE8
};
struct ID3D12Device_140A238C0
{
    const ID3D12DeviceVtbl_140A238C0* pVtbl;
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A238C0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A238C0* pDevice;            // 0x68
    char pad70[0xA8 - 0x70];
    void* pA8;                                  // 0xA8
    char padB0[0x2D0 - 0xB0];
    ResidencyManager_140A238C0 tResidency;      // 0x2D0

    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreatePlacedResource(void* pHeap, unsigned long long nOffset, const ResourceDesc_140A238C0* pDesc, int nState, const void* pClear, const void* pId, void** ppResource)
    {
        int hResult = pDevice->pVtbl->CreatePlacedResource(pDevice, pHeap, nOffset, pDesc, nState, pClear, pId, ppResource);
        if (hResult < 0)
            return sub_0000000140A15620(2, "pm_dx12::Device::CreatePlacedResource", sub_0000000140A222E0(hResult), "CreatePlacedResource Failed");
        return ErrorInfo_0000000140A31210(0, 0, 0);
    }
    ErrorInfo_0000000140A31210 CreatePlacedBuffer(const HeapPlace_140A238C0* pPlace, const BufferDesc_140A238C0* pDesc, unsigned char nState, Buffer_140A238C0** ppBuffer);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A238C0
{
    F tFunc;
    bool bActive;

    Guard_140A238C0(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A238C0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// Makes a buffer in a heap at an offset.
// 0x0000000140A238C0
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreatePlacedBuffer(const HeapPlace_140A238C0* pPlace, const BufferDesc_140A238C0* pDesc, unsigned char nState, Buffer_140A238C0** ppBuffer)
{
    Buffer_140A238C0* pNew = (Buffer_140A238C0*)sub_0000000140A369E0((Allocator_0000000140A369E0*)pAllocator);
    auto tClean = [&]
    {
        if (pNew)
        {
            if (pNew->tManaged.pUnderlying)
                tResidency.End(&pNew->tManaged);
            if (pNew->pResource)
            {
                pNew->pResource->Release();
                pNew->pResource = nullptr;
            }
            pAllocator->Free(pNew);
        }
    };
    Guard_140A238C0<decltype(tClean)> tGuard(tClean);
    pNew->nUses = pDesc->nUses;
    pNew->nKind = pDesc->nKind;
    pNew->nFlag = pDesc->nFlag;
    pNew->nStride = pDesc->nStride;
    pNew->nSize = pDesc->nSize;
    D3DResourceDesc_140A238C0 tDesc = D3DResourceDesc_140A238C0::Buffer(pDesc->nSize);
    if (pDesc->nUses & 0x400)
        tDesc.nFlags |= 4;
    Heap_140A238C0* pHeap = pPlace->pHeap;
    ErrorInfo_0000000140A31210 tInit;
    if (Failed_140A238C0(tInit = CreatePlacedResource(pHeap->pHeap, pPlace->nOffset, &tDesc, g_0000000141670840[nState], nullptr, g_0000000141766250, (void**)&pNew->pResource)))
        return tInit;
    pNew->nAddress = pNew->pResource->GetGPUVirtualAddress();
    pNew->pManaged = &pHeap->tManaged;
    *ppBuffer = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
