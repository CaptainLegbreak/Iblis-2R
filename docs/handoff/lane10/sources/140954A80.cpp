#include <atomic>

struct Resource_14089C0D0
{
    char unk0x00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4

    void Release();   // 0x000000014089C0D0
};
struct ResourceRef_1408E13E0
{
    Resource_14089C0D0* p;

    ResourceRef_1408E13E0(const ResourceRef_1408E13E0& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
    ~ResourceRef_1408E13E0()
    {
        if (p)
            p->Release();
    }
};

struct Owner_1408E13E0
{
    char unk0x00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8
};
void sub_00000001408AA1F0(Owner_1408E13E0* pOwner, ResourceRef_1408E13E0 tResource, long long nArg2, long long nArg3);   // 0x00000001408AA1F0
// iblis: differs both numbers are loaded here as 64-bit values

struct RefCount_1408E1B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddUse()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_weak(nCount, nCount + 1))
                return true;
        }
        return false;
    }
};

struct Data_1408E1D70
{
    char pad00[8];
    long long nFirst;                       // 0x08
    long long nSecond;                      // 0x10
};

// A shared reference.
struct Shared_1408E1D70
{
    Data_1408E1D70* p;                      // 0x00
    RefCount_1408E1B00* pRep;               // 0x08

    __forceinline Shared_1408E1D70(const Shared_1408E1D70& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct OwnerRef_1408E1D70
{
    Owner_1408E13E0* p;

    __forceinline OwnerRef_1408E1D70(const OwnerRef_1408E1D70& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};

struct ResourcePointer_1408E1D70
{
    Resource_14089C0D0* p;

    __forceinline ResourcePointer_1408E1D70(const ResourcePointer_1408E1D70& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};

void sub_00000001408E1A70(void* pMember);   // 0x00000001408E1A70

inline void Load_1408E1D70(const OwnerRef_1408E1D70& tOwner, ResourceRef_1408E13E0 tResource, long long nFirst, long long nSecond)
{
    unsigned char nExpected = 2;
    if (tOwner.p->nState.compare_exchange_strong(nExpected, 3))
        sub_00000001408AA1F0(tOwner.p, tResource, nFirst, nSecond);
}

struct Lambda_1408E1D70
{
    OwnerRef_1408E1D70 tOwner;              // 0x00
    Shared_1408E1D70 tData;                 // 0x08
    ResourcePointer_1408E1D70 tResource;    // 0x18

    __forceinline Lambda_1408E1D70(const Lambda_1408E1D70& t) : tOwner(t.tOwner), tData(t.tData), tResource(t.tResource) {}
    __forceinline ~Lambda_1408E1D70() { sub_00000001408E1A70(this); }
};

struct Argument_1408E1D70
{
    void* p;
};

struct Holder_1408E1D70
{
    const void* pVtbl;                      // 0x00
    Lambda_1408E1D70 tLambda;               // 0x08

    bool Run(Argument_1408E1D70 tArgument);
};

// Runs the queued job on a copy of what it holds: the owner loads from the resource unless another thread took it on.
// 0x00000001408E1D70
bool Holder_1408E1D70::Run(Argument_1408E1D70 tArgument)
{
    Lambda_1408E1D70 tCopy(tLambda);
    Load_1408E1D70(tCopy.tOwner, (const ResourceRef_1408E13E0&)tCopy.tResource, tCopy.tData.p->nFirst, tCopy.tData.p->nSecond);
    Argument_1408E1D70 tKeep(tArgument);
    return true;
}
