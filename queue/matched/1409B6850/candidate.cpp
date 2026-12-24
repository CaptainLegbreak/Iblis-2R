#include <string.h>

struct Allocator_1409B6850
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
struct IUnknown_1409B6850
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ComPtr_1409B6850
{
    IUnknown_1409B6850* p;                      // 0x00

    ComPtr_1409B6850() : p(nullptr) {}
    ~ComPtr_1409B6850()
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
void sub_00000001409AC670(Owner_A1F280* owner, Item_A1F280* item);   // 0x00000001409AC670
struct Pool_1409AC740;
struct Block_1409AC740;
void sub_00000001409AC740(Pool_1409AC740* pPool, Block_1409AC740* pBlock);   // 0x00000001409AC740

// An object whose residency is managed.
struct ManagedObject_1409B6850
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
    char pad10[0x40 - 0x10];
};
struct ResidencyManager_1409B6850
{
    char pad00[0x170];

    void Begin(ManagedObject_1409B6850* p) { sub_00000001409AC670((Owner_A1F280*)this, (Item_A1F280*)p); }
    void End(ManagedObject_1409B6850* p) { sub_00000001409AC740((Pool_1409AC740*)this, (Block_1409AC740*)p); }
};
struct Allocator_00000001409C4090;
struct Entry_00000001409C4090;
Entry_00000001409C4090* sub_00000001409C4090(Allocator_00000001409C4090* pAllocator);   // 0x00000001409C4090

struct TextureDesc_1409B6850;
struct Texture_1409B6850
{
    int nId;                                    // 0x00
    IUnknown_1409B6850* pResource;              // 0x08
    char pad10[0x20 - 0x10];
    ManagedObject_1409B6850 tManaged;           // 0x20
};

struct Device_00000001409BE600
{
    char pad00[0x10];
    Allocator_1409B6850* pAllocator;            // 0x10
    char pad18[0x50];
    void* pDevice;                              // 0x68
    char pad70[0xA8 - 0x70];
    void* pA8;                                  // 0xA8
    char padB0[0x2D0 - 0xB0];
    ResidencyManager_1409B6850 tResidency;      // 0x2D0

    ErrorInfo_00000001409BE600 sub_00000001409B8EE0(const TextureDesc_1409B6850* pDesc, unsigned char nState, Texture_1409B6850* pTexture, bool b5);   // 0x00000001409B8EE0
    ErrorInfo_00000001409BE600 CreateTexture(const TextureDesc_1409B6850* pDesc, unsigned char nState, Texture_1409B6850** ppTexture);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B6850
{
    F tFunc;
    bool bActive;

    Guard_1409B6850(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B6850()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// Makes a texture; frees it again when it can't be initialised.
// 0x00000001409B6850
ErrorInfo_00000001409BE600 Device_00000001409BE600::CreateTexture(const TextureDesc_1409B6850* pDesc, unsigned char nState, Texture_1409B6850** ppTexture)
{
    Texture_1409B6850* pNew = (Texture_1409B6850*)sub_00000001409C4090((Allocator_00000001409C4090*)pAllocator);
    auto tClean = [&]
    {
        Texture_1409B6850* pTexture = pNew;
        if (pTexture)
        {
            if (pTexture->tManaged.pUnderlying)
                tResidency.End(&pTexture->tManaged);
            if (pTexture->pResource)
            {
                pTexture->pResource->Release();
                pTexture->pResource = nullptr;
            }
            pAllocator->Free(pTexture);
        }
    };
    Guard_1409B6850<decltype(tClean)> tGuard(tClean);
    ErrorInfo_00000001409BE600 tInit = sub_00000001409B8EE0(pDesc, nState, pNew, true);
    if (tInit.nKind)
        return tInit;
    *ppTexture = pNew;
    tGuard.Dismiss();
    return ErrorInfo_00000001409BE600(0, 0, 0);
}
