#include <intrin.h>
#include <new>
#include <string.h>

struct Allocator_140A24DA0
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
struct IUnknown_140A24DA0
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
extern volatile long g_0000000141D0B0CC;   // 0x0000000141D0B0CC

struct ComPtr_140A24DA0
{
    IUnknown_140A24DA0* p;                      // 0x00

    ComPtr_140A24DA0() : p(nullptr) {}
    ~ComPtr_140A24DA0()
    {
        if (p)
        {
            p->Release();
            p = nullptr;
        }
    }
};
inline int NextId_140A24DA0()
{
    long nOld = _InterlockedExchangeAdd(&g_0000000141D0B0CC, 1);
    return nOld + 1;
}

struct Owner_A1F280;
struct Item_A1F280;
void sub_0000000140A1F280(Owner_A1F280* owner, Item_A1F280* item);   // 0x0000000140A1F280
struct Pool_140A1F350;
struct Block_140A1F350;
void sub_0000000140A1F350(Pool_140A1F350* pPool, Block_140A1F350* pBlock);   // 0x0000000140A1F350

struct ListEntry_140A24DA0
{
    ListEntry_140A24DA0* pNext;                 // 0x00
    ListEntry_140A24DA0* pPrev;                 // 0x08

    ListEntry_140A24DA0() : pNext(nullptr), pPrev(nullptr) {}
};
// An object whose residency is managed.
struct ManagedObject_140A24DA0
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
    unsigned long long nSize;                   // 0x10
    unsigned long long nLastSyncPoint;          // 0x18
    unsigned long long nLastUsed;               // 0x20
    bool aUsedOn[8];                            // 0x28
    ListEntry_140A24DA0 tEntry;                 // 0x30

    ManagedObject_140A24DA0() : nStatus(0), pUnderlying(nullptr), nSize(0), nLastSyncPoint(0), nLastUsed(0) { memset(aUsedOn, 0, sizeof aUsedOn); }
    void Initialize(void* pObject, unsigned long long nObjectSize, unsigned long long nSyncPoint)
    {
        pUnderlying = pObject;
        nSize = nObjectSize;
        nLastSyncPoint = nSyncPoint;
    }
};
inline bool Lacks_140A24DA0(unsigned char nFlags, unsigned char nMask) { return (nFlags & nMask) == 0; }
struct ResidencyManager_140A24DA0
{
    char pad00[0x170];

    void Begin(ManagedObject_140A24DA0* p) { sub_0000000140A1F280((Owner_A1F280*)this, (Item_A1F280*)p); }
    void End(ManagedObject_140A24DA0* p) { sub_0000000140A1F350((Pool_140A1F350*)this, (Block_140A1F350*)p); }
};
struct HeapDesc_140A24DA0
{
    unsigned char nKind;                        // 0x00
    unsigned char nUses;                        // 0x01
    unsigned int nAlignment;                    // 0x04
    unsigned long long nSize;                   // 0x08
};
struct Heap_140A24DA0
{
    int nId = NextId_140A24DA0();               // 0x00
    IUnknown_140A24DA0* pHeap = nullptr;        // 0x08
    unsigned int nKind : 2;                     // 0x10
    unsigned int nUses : 4;
    unsigned int nAlignment;                    // 0x14
    unsigned long long nSize;                   // 0x18
    ManagedObject_140A24DA0 tManaged;           // 0x20
    ManagedObject_140A24DA0* pManaged = nullptr;   // 0x60

    Heap_140A24DA0() = default;
};
struct HeapProperties_140A24DA0
{
    int nType;                                  // 0x00
    int nPageProperty;                          // 0x04
    int nMemoryPool;                            // 0x08
    unsigned int nCreationNodeMask;             // 0x0C
    unsigned int nVisibleNodeMask;              // 0x10
};
struct D3D12HeapDesc_140A24DA0
{
    unsigned long long nSize;                   // 0x00
    HeapProperties_140A24DA0 tProperties;       // 0x08
    unsigned long long nAlignment;              // 0x20
    int nFlags;                                 // 0x28
};
extern const int g_00000001416707E0[];   // 0x00000001416707E0
extern const char g_00000001417678A0[];   // 0x00000001417678A0

struct ID3D12Device_140A24DA0;
struct ID3D12DeviceVtbl_140A24DA0
{
    void* aSlots[28];
    int (*CreateHeap)(ID3D12Device_140A24DA0* pThis, const D3D12HeapDesc_140A24DA0* pDesc, const void* pId, void** ppHeap);   // 0xE0
};
struct ID3D12Device_140A24DA0
{
    const ID3D12DeviceVtbl_140A24DA0* pVtbl;
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A24DA0* pAllocator;            // 0x10
    char pad18[0x50];
    ID3D12Device_140A24DA0* pDevice;            // 0x68
    char pad70[0xA8 - 0x70];
    void* pA8;                                  // 0xA8
    char padB0[0x2D0 - 0xB0];
    ResidencyManager_140A24DA0 tResidency;      // 0x2D0

    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 CreateHeap(const HeapDesc_140A24DA0* pDesc, Heap_140A24DA0** ppHeap);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A24DA0
{
    F tFunc;
    bool bActive;

    Guard_140A24DA0(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A24DA0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// pm_dx12::Device::CreateHeap: makes a D3D12 heap and puts it under residency management.
// 0x0000000140A24DA0
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateHeap(const HeapDesc_140A24DA0* pDesc, Heap_140A24DA0** ppHeap)
{
    D3D12HeapDesc_140A24DA0 tHeap = {};
    tHeap.nSize = pDesc->nSize;
    tHeap.nAlignment = pDesc->nAlignment;
    tHeap.tProperties = { g_00000001416707E0[pDesc->nKind], 0, 0, 1, 1 };
    if ((pDesc->nUses & 3) == 0)
        tHeap.nFlags |= 4;
    if (Lacks_140A24DA0(pDesc->nUses, 4))
        tHeap.nFlags |= 0x80;
    if (Lacks_140A24DA0(pDesc->nUses, 8))
        tHeap.nFlags |= 0x40;
    if (pA8)
        tHeap.nFlags |= 0x1000;
    Heap_140A24DA0* pNew = new (pAllocator->Allocate(sizeof(Heap_140A24DA0), 8)) Heap_140A24DA0();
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
    Guard_140A24DA0<decltype(tClean)> tGuard(tClean);
    pNew->nKind = pDesc->nKind;
    pNew->nUses = pDesc->nUses;
    pNew->nAlignment = pDesc->nAlignment;
    pNew->nSize = pDesc->nSize;
    int hResult = pDevice->pVtbl->CreateHeap(pDevice, &tHeap, g_00000001417678A0, (void**)&pNew->pHeap);
    if (hResult < 0)
        return sub_0000000140A15620(2, "pm_dx12::Device::CreateHeap", sub_0000000140A222E0(hResult), "CreateHeap Failed");
    pNew->tManaged.Initialize(pNew->pHeap, tHeap.nSize, 0);
    tResidency.Begin(&pNew->tManaged);
    pNew->pManaged = &pNew->tManaged;
    *ppHeap = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
