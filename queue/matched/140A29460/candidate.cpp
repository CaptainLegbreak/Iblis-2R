#include <string.h>

struct Allocator_140A29460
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
struct IUnknown_140A29460
{
    virtual int QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

struct ComPtr_140A29460
{
    IUnknown_140A29460* p;                      // 0x00

    ComPtr_140A29460() : p(nullptr) {}
    ~ComPtr_140A29460()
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
struct ManagedObject_140A29460
{
    int nStatus;                                // 0x00
    void* pUnderlying;                          // 0x08
    char pad10[0x40 - 0x10];
};
struct ResidencyManager_140A29460
{
    char pad00[0x170];

    void Begin(ManagedObject_140A29460* p) { sub_0000000140A1F280((Owner_A1F280*)this, (Item_A1F280*)p); }
    void End(ManagedObject_140A29460* p) { sub_0000000140A1F350((Pool_140A1F350*)this, (Block_140A1F350*)p); }
};
struct Allocator_0000000140A36D80;
struct Entry_0000000140A36D80;
Entry_0000000140A36D80* sub_0000000140A36D80(Allocator_0000000140A36D80* pAllocator);   // 0x0000000140A36D80

struct TextureDesc_140A29460;
struct Texture_140A29460
{
    int nId;                                    // 0x00
    IUnknown_140A29460* pResource;              // 0x08
    char pad10[0x20 - 0x10];
    ManagedObject_140A29460 tManaged;           // 0x20
};

struct Device_0000000140A31210
{
    char pad00[0x10];
    Allocator_140A29460* pAllocator;            // 0x10
    char pad18[0x50];
    void* pDevice;                              // 0x68
    char pad70[0xA8 - 0x70];
    void* pA8;                                  // 0xA8
    char padB0[0x2D0 - 0xB0];
    ResidencyManager_140A29460 tResidency;      // 0x2D0

    ErrorInfo_0000000140A31210 sub_0000000140A2BAF0(const TextureDesc_140A29460* pDesc, unsigned char nState, Texture_140A29460* pTexture, bool b5);   // 0x0000000140A2BAF0
    ErrorInfo_0000000140A31210 CreateTexture(const TextureDesc_140A29460* pDesc, unsigned char nState, Texture_140A29460** ppTexture);
};

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A29460
{
    F tFunc;
    bool bActive;

    Guard_140A29460(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A29460()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// Makes a texture; frees it again when it can't be initialised.
// 0x0000000140A29460
ErrorInfo_0000000140A31210 Device_0000000140A31210::CreateTexture(const TextureDesc_140A29460* pDesc, unsigned char nState, Texture_140A29460** ppTexture)
{
    Texture_140A29460* pNew = (Texture_140A29460*)sub_0000000140A36D80((Allocator_0000000140A36D80*)pAllocator);
    auto tClean = [&]
    {
        Texture_140A29460* pTexture = pNew;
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
    Guard_140A29460<decltype(tClean)> tGuard(tClean);
    ErrorInfo_0000000140A31210 tInit = sub_0000000140A2BAF0(pDesc, nState, pNew, true);
    if (tInit.nKind)
        return tInit;
    *ppTexture = pNew;
    tGuard.Dismiss();
    return ErrorInfo_0000000140A31210(0, 0, 0);
}
