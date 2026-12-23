#include <atomic>

struct Resource_14090D6F0
{
    char unk0x00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4

    void Release();   // 0x000000014090D6F0
};
struct ResourceRef_1409540F0
{
    Resource_14090D6F0* p;

    ResourceRef_1409540F0(const ResourceRef_1409540F0& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
    ~ResourceRef_1409540F0()
    {
        if (p)
            p->Release();
    }
};

struct Owner_1409540F0
{
    char unk0x00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8
};
void sub_000000014091B800(Owner_1409540F0* pOwner, ResourceRef_1409540F0 tResource, long long nArg2, long long nArg3);   // 0x000000014091B800
// iblis: differs both numbers are loaded here as 64-bit values

struct RefCount_140954810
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

struct Data_140954A80
{
    char pad00[8];
    long long nFirst;                       // 0x08
    long long nSecond;                      // 0x10
};

// A shared reference.
struct Shared_140954A80
{
    Data_140954A80* p;                      // 0x00
    RefCount_140954810* pRep;               // 0x08

    __forceinline Shared_140954A80(const Shared_140954A80& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
};

struct OwnerRef_140954A80
{
    Owner_1409540F0* p;

    __forceinline OwnerRef_140954A80(const OwnerRef_140954A80& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};

struct ResourcePointer_140954A80
{
    Resource_14090D6F0* p;

    __forceinline ResourcePointer_140954A80(const ResourcePointer_140954A80& tOther) : p(tOther.p)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};

void sub_0000000140954780(void* pMember);   // 0x0000000140954780

inline void Load_140954A80(const OwnerRef_140954A80& tOwner, ResourceRef_1409540F0 tResource, long long nFirst, long long nSecond)
{
    unsigned char nExpected = 2;
    if (tOwner.p->nState.compare_exchange_strong(nExpected, 3))
        sub_000000014091B800(tOwner.p, tResource, nFirst, nSecond);
}

struct Lambda_140954A80
{
    OwnerRef_140954A80 tOwner;              // 0x00
    Shared_140954A80 tData;                 // 0x08
    ResourcePointer_140954A80 tResource;    // 0x18

    __forceinline Lambda_140954A80(const Lambda_140954A80& t) : tOwner(t.tOwner), tData(t.tData), tResource(t.tResource) {}
    __forceinline ~Lambda_140954A80() { sub_0000000140954780(this); }
};

struct Argument_140954A80
{
    void* p;
};

struct Holder_140954A80
{
    const void* pVtbl;                      // 0x00
    Lambda_140954A80 tLambda;               // 0x08

    bool Run(Argument_140954A80 tArgument);
};

// Runs the queued job on a copy of what it holds: the owner loads from the resource unless another thread took it on.
// 0x0000000140954A80
bool Holder_140954A80::Run(Argument_140954A80 tArgument)
{
    Lambda_140954A80 tCopy(tLambda);
    Load_140954A80(tCopy.tOwner, (const ResourceRef_1409540F0&)tCopy.tResource, tCopy.tData.p->nFirst, tCopy.tData.p->nSecond);
    Argument_140954A80 tKeep(tArgument);
    return true;
}
