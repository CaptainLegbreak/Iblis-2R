#include <intrin.h>
#include <new>
#include <string.h>

struct Allocator_1409B2190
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
struct IUnknown_1409B2190
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct ComPtr_1409B2190
{
    IUnknown_1409B2190* p;                      // 0x00

    ComPtr_1409B2190() : p(nullptr) {}
    ~ComPtr_1409B2190()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
inline int NextId_1409B2190()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141C1DD88, 1);
    return nOld + 1;
}

struct Owner_A1F280;
struct Item_A1F280;
void sub_00000001409AC670(Owner_A1F280* owner, Item_A1F280* item);   // 0x00000001409AC670
struct Pool_1409AC740;
struct Block_1409AC740;
void sub_00000001409AC740(Pool_1409AC740* pPool, Block_1409AC740* pBlock);   // 0x00000001409AC740

struct ListEntry_1409B2190
{
    ListEntry_1409B2190* pNext;                 // 0x00
    ListEntry_1409B2190* pPrev;                 // 0x08

    ListEntry_1409B2190() : pNext(nullptr), pPrev(nullptr) {}
};
// An object whose residency is managed.
struct ManagedObject_1409B2190
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
    unsigned long long nSize;                   // 0x10
    unsigned long long nLastSyncPoint;          // 0x18
    unsigned long long nLastUsed;               // 0x20
    bool aUsedOn[8];                            // 0x28
    ListEntry_1409B2190 tEntry;                 // 0x30

    ManagedObject_1409B2190() : nStatus(0), pUnderlying(nullptr), nSize(0), nLastSyncPoint(0), nLastUsed(0) { memset(aUsedOn, 0, sizeof aUsedOn); }
    void Initialize(void* pObject, unsigned long long nObjectSize, unsigned long long nSyncPoint)
    {
        pUnderlying = pObject;
        nSize = nObjectSize;
        nLastSyncPoint = nSyncPoint;
    }
};
inline bool Lacks_1409B2190(unsigned char nFlags, unsigned char nMask) { return (nFlags & nMask) == 0; }
struct ResidencyManager_1409B2190
{
    char pad00[0x170];

    void Begin(ManagedObject_1409B2190* p) { sub_00000001409AC670((Owner_A1F280*)this, (Item_A1F280*)p); }
    void End(ManagedObject_1409B2190* p) { sub_00000001409AC740((Pool_1409AC740*)this, (Block_1409AC740*)p); }
};
struct HeapDesc_1409B2190
{
    unsigned char nKind;                        // 0x00
    unsigned char nUses;                        // 0x01
    unsigned int nAlignment;                    // 0x04
    unsigned long long nSize;                   // 0x08
};
struct Heap_1409B2190
{
    int nId = NextId_1409B2190();               // 0x00
    IUnknown_1409B2190* pHeap = nullptr;        // 0x08
    unsigned int nKind : 2;                     // 0x10
    unsigned int nUses : 4;
    unsigned int nAlignment;                    // 0x14
    unsigned long long nSize;                   // 0x18
    ManagedObject_1409B2190 tManaged;           // 0x20
    ManagedObject_1409B2190* pManaged = nullptr;   // 0x60

    Heap_1409B2190() = default;
};
struct HeapProperties_1409B2190
{
    int nType;                                  // 0x00
    int nPageProperty;                          // 0x04
    int nMemoryPool;                            // 0x08
    unsigned int nCreationNodeMask;             // 0x0C
    unsigned int nVisibleNodeMask;              // 0x10
};
struct D3D12HeapDesc_1409B2190
{
    unsigned long long nSize;                   // 0x00
    HeapProperties_1409B2190 tProperties;       // 0x08
    unsigned long long nAlignment;              // 0x20
    int nFlags;                                 // 0x28
};
extern const int g_000000014158EA18[];   // 0x000000014158EA18
extern const char g_000000014167A698[];   // 0x000000014167A698

struct ID3D12Device_1409B2190;
struct ID3D12DeviceVtbl_1409B2190
{
    void* aSlots[28];
    int (*CreateHeap)(ID3D12Device_1409B2190* pThis, const D3D12HeapDesc_1409B2190* pDesc, const void* pId, void** ppHeap);   // 0xE0
};
struct ID3D12Device_1409B2190
{
    const ID3D12DeviceVtbl_1409B2190* pVtbl;
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B2190* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_1409B2190* pDevice;            // 0x68
    char pad70[0xA8 - 0x70];
    void* pA8;                                  // 0xA8
    char padB0[0x2D0 - 0xB0];
    ResidencyManager_1409B2190 tResidency;      // 0x2D0

    ErrorInfo_00000001409BE600 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 CreateHeap(const HeapDesc_1409B2190* pDesc, Heap_1409B2190** ppHeap);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B2190
{
    F tFunc;
    bool bActive;

    Guard_1409B2190(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B2190()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateHeap: makes a D3D12 heap and puts it under residency management.
// 0x00000001409B2190
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateHeap(const HeapDesc_1409B2190* pDesc, Heap_1409B2190** ppHeap)
{
    D3D12HeapDesc_1409B2190 tHeap = {};
    tHeap.nSize = pDesc->nSize;
    tHeap.nAlignment = pDesc->nAlignment;
    tHeap.tProperties = { g_000000014158EA18[pDesc->nKind], 0, 0, 1, 1 };
    if ((pDesc->nUses & 3) == 0)
        tHeap.nFlags |= 4;
    if (Lacks_1409B2190(pDesc->nUses, 4))
        tHeap.nFlags |= 0x80;
    if (Lacks_1409B2190(pDesc->nUses, 8))
        tHeap.nFlags |= 0x40;
    if (pA8)
        tHeap.nFlags |= 0x1000;
    Heap_1409B2190* pNew = new (pAllocator->Allocate(sizeof(Heap_1409B2190), 8)) Heap_1409B2190();
    auto tClean = [&]
    {
        if (pNew)
        {
            if (pNew->tManaged.pUnderlying)
                tResidency.End(&pNew->tManaged);
            if (pNew->pHeap)
            {
                pNew->pHeap->Release();
                pNew->pHeap = nullptr;
            }
            pAllocator->Free(pNew);
        }
    };
    Guard_1409B2190<decltype(tClean)> tGuard(tClean);
    pNew->nKind = pDesc->nKind;
    pNew->nUses = pDesc->nUses;
    pNew->nAlignment = pDesc->nAlignment;
    pNew->nSize = pDesc->nSize;
    int hResult = pDevice->pVtbl->CreateHeap(pDevice, &tHeap, g_000000014167A698, (void**)&pNew->pHeap);
    if (hResult < 0)
        return sub_00000001409A2A10(2, "pm_dx12::Device::CreateHeap", sub_00000001409AF6D0(hResult), "CreateHeap Failed");
    pNew->tManaged.Initialize(pNew->pHeap, tHeap.nSize, 0);
    tResidency.Begin(&pNew->tManaged);
    pNew->pManaged = &pNew->tManaged;
    *ppHeap = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
