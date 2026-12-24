#include <intrin.h>
#include <new>
#include <string.h>

struct Allocator_140A23630
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_140A23630
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_140A23630() {}
    ErrorInfo_140A23630(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};
struct IUnknown_140A23630
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct Owner_A1F280;
struct Item_A1F280;
void sub_0000000140A1F280(Owner_A1F280* owner, Item_A1F280* item);   // 0x0000000140A1F280
struct Pool_140A1F350;
struct Block_140A1F350;
void sub_0000000140A1F350(Pool_140A1F350* pPool, Block_140A1F350* pBlock);   // 0x0000000140A1F350

struct ListEntry_140A23630
{
    ListEntry_140A23630* pNext;                 // 0x00
    ListEntry_140A23630* pPrev;                 // 0x08

    ListEntry_140A23630() : pNext(nullptr), pPrev(nullptr) {}
};
struct ManagedObject_140A23630
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
    unsigned long long nSize;                   // 0x10
    unsigned long long nLastSyncPoint;          // 0x18
    unsigned long long nLastUsed;               // 0x20
    bool aUsedOn[8];                            // 0x28
    ListEntry_140A23630 tEntry;                 // 0x30

    ManagedObject_140A23630() : nStatus(0), pUnderlying(nullptr), nSize(0), nLastSyncPoint(0), nLastUsed(0) { memset(aUsedOn, 0, sizeof aUsedOn); }
    void Initialize(void* pObject, unsigned long long nObjectSize, unsigned long long nSyncPoint)
    {
        pUnderlying = pObject;
        nSize = nObjectSize;
        nLastSyncPoint = nSyncPoint;
    }
};
struct ResidencyManager_140A23630
{
    char pad00[0x170];

    void Begin(ManagedObject_140A23630* p) { sub_0000000140A1F280((Owner_A1F280*)this, (Item_A1F280*)p); }
    void End(ManagedObject_140A23630* p) { sub_0000000140A1F350((Pool_140A1F350*)this, (Block_140A1F350*)p); }
};

struct ID3D12Resource_140A23630;
struct BufferDesc_140A23630
{
    unsigned char nKind;                        // 0x00
    char pad01[3];
    unsigned int nUses;                         // 0x04
    unsigned int nFlags;                        // 0x08
    unsigned int nSize;                         // 0x0C
    unsigned int nStride;                       // 0x10
};
struct Buffer_140A23630
{
    int nId;                                    // 0x00
    ID3D12Resource_140A23630* pResource;        // 0x08
    unsigned long long nAddress;                // 0x10
    unsigned int nKind : 2;                     // 0x18
    unsigned int nUses : 14;
    unsigned int bFlag : 1;
    unsigned int nStride : 12;
    unsigned int nSize;                         // 0x1C
    ManagedObject_140A23630 tManaged;           // 0x20
    ManagedObject_140A23630* pManaged;          // 0x60
};
struct D3D12_HEAP_PROPERTIES_140A23630
{
    int nType;                                  // 0x00
    int nPageProperty;                          // 0x04
    int nMemoryPool;                            // 0x08
    unsigned int nCreationNodeMask;             // 0x0C
    unsigned int nVisibleNodeMask;              // 0x10
};
struct D3D12_RESOURCE_DESC_140A23630
{
    int nDimension;                             // 0x00
    unsigned long long nAlignment;              // 0x08
    unsigned long long nWidth;                  // 0x10
    unsigned int nHeight;                       // 0x18
    unsigned short nDepthOrArraySize;           // 0x1C
    unsigned short nMipLevels;                  // 0x1E
    int nFormat;                                // 0x20
    unsigned int nSampleCount;                  // 0x24
    unsigned int nSampleQuality;                // 0x28
    int nLayout;                                // 0x2C
    unsigned int nFlags;                        // 0x30
};
struct D3D12_RESOURCE_ALLOCATION_INFO_140A23630
{
    unsigned long long nSize;                   // 0x00
    unsigned long long nAlignment;              // 0x08
};

extern const int g_00000001416707E0[];   // 0x00000001416707E0
extern const int g_0000000141670840[];   // 0x0000000141670840
extern const char g_0000000141766250[];  // 0x0000000141766250

struct ID3D12Device_140A23630;
struct ID3D12ResourceVtbl_140A23630
{
    void* aSlots[2];
    unsigned long (*Release)(ID3D12Resource_140A23630* pThis);   // 0x10
    void* aSlots2[8];
    unsigned long long (*GetGPUVirtualAddress)(ID3D12Resource_140A23630* pThis);   // 0x58
};
struct ID3D12Resource_140A23630
{
    const ID3D12ResourceVtbl_140A23630* pVtbl;
};

struct ID3D12Device_140A23630
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual D3D12_RESOURCE_ALLOCATION_INFO_140A23630 GetResourceAllocationInfo(unsigned int nVisibleMask, unsigned int nNumResourceDescs, const D3D12_RESOURCE_DESC_140A23630* pDescs);
    virtual void Slot26();
    virtual int CreateCommittedResource(const D3D12_HEAP_PROPERTIES_140A23630* pHeap, unsigned int nHeapFlags, const D3D12_RESOURCE_DESC_140A23630* pDesc, int nInitialState, const void* pOptimizedClearValue, const void* pIid, void** ppResource);
};

Buffer_140A23630* sub_0000000140A369E0(Allocator_140A23630* pAllocator);   // 0x0000000140A369E0

struct Device_0000000140A23630
{
    char pad00[0x10];
    Allocator_140A23630* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A23630* pDevice;            // 0x68
    char pad70[0xA8 - 0x70];
    void* pA8;                                  // 0xA8
    char padB0[0x2D0 - 0xB0];
    ResidencyManager_140A23630 tResidency;      // 0x2D0

    ErrorInfo_140A23630 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_140A23630 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_140A23630 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_140A23630 CreateBuffer(const BufferDesc_140A23630* pDesc, unsigned char nState, Buffer_140A23630** ppBuffer);
};

template <class F> struct Guard_140A23630
{
    F tFunc;
    bool bActive;

    Guard_140A23630(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A23630()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateBuffer: makes a D3D12 buffer resource and puts it under residency management.
// 0x0000000140A23630
ErrorInfo_140A23630 Device_0000000140A23630::CreateBuffer(const BufferDesc_140A23630* pDesc, unsigned char nState, Buffer_140A23630** ppBuffer)
{
    Buffer_140A23630* pNew = sub_0000000140A369E0(pAllocator);
    auto tClean = [&]
    {
        if (pNew)
        {
            if (pNew->tManaged.pUnderlying)
                tResidency.End(&pNew->tManaged);
            if (pNew->pResource)
            {
                pNew->pResource->pVtbl->Release(pNew->pResource);
                pNew->pResource = nullptr;
            }
            pAllocator->Free(pNew);
        }
    };
    Guard_140A23630<decltype(tClean)> tGuard(tClean);

    D3D12_HEAP_PROPERTIES_140A23630 tHeap = {};
    tHeap.nType = g_00000001416707E0[pDesc->nKind];
    tHeap.nCreationNodeMask = 1;
    tHeap.nVisibleNodeMask = 1;

    D3D12_RESOURCE_DESC_140A23630 tDesc = {};
    tDesc.nDimension = 1;
    tDesc.nWidth = pDesc->nSize;
    tDesc.nHeight = 1;
    tDesc.nDepthOrArraySize = 1;
    tDesc.nMipLevels = 1;
    tDesc.nFormat = 0;
    tDesc.nSampleCount = 1;
    tDesc.nLayout = 1;
    tDesc.nFlags = (pDesc->nUses & 0x400) ? 4u : 0u;

    pNew->nKind = pDesc->nKind;
    pNew->nUses = pDesc->nUses;
    pNew->bFlag = pDesc->nFlags;
    pNew->nStride = pDesc->nStride;
    pNew->nSize = pDesc->nSize;


    int nResourceState = g_0000000141670840[nState];
    if (pDesc->nUses & 0x100)
        nResourceState = 0x400000;
    int hResult = pDevice->CreateCommittedResource(
        &tHeap,
        pA8 ? 0x1000u : 0u,
        &tDesc,
        nResourceState,
        nullptr,
        g_0000000141766250,
        (void**)&pNew->pResource);
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateBuffer", sub_0000000140A222E0(hResult), "CreateCommittedResource Failed");

    pNew->nAddress = pNew->pResource->pVtbl->GetGPUVirtualAddress(pNew->pResource);
    pNew->tManaged.Initialize(pNew->pResource, pDevice->GetResourceAllocationInfo(0, 1, &tDesc).nSize, 0);
    tResidency.Begin(&pNew->tManaged);
    pNew->pManaged = &pNew->tManaged;
    *ppBuffer = pNew;
    tGuard.Dismiss();
    return ErrorInfo_140A23630(0, 0, 0);
}
