extern "C" long _InterlockedExchangeAdd(long volatile* p, long n);
extern "C" long _InterlockedCompareExchange(long volatile* p, long nNew, long nOld);
extern "C" char _InterlockedCompareExchange8(char volatile* p, char nNew, char nOld);

struct Resource_14089C0D0
{
    char unk0x00[0xC4];
    long nRefs;                 // 0xC4

    void Release();   // 0x000000014089C0D0
};
struct ResourceRef_1408E13E0
{
    Resource_14089C0D0* p;

    ResourceRef_1408E13E0(const ResourceRef_1408E13E0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    __forceinline ResourceRef_1408E13E0(Resource_14089C0D0* q) : p(q) { if (p) _InterlockedExchangeAdd(&p->nRefs, 1); }
    ~ResourceRef_1408E13E0()
    {
        if (p)
            p->Release();
    }
};

struct Owner_1408E13E0
{
    char unk0x00[0xC4];
    long nRefs;                 // 0xC4
    char nState;      // 0xC8
};
void sub_00000001408AA1F0(Owner_1408E13E0* pOwner, ResourceRef_1408E13E0 tResource, long long nArg2, long long nArg3);   // 0x00000001408AA1F0
// iblis: differs both numbers are loaded here as 64-bit values

struct RefCount_1408E1B00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                 // 0x08
    long nWeaks;                // 0x0C

    bool AddUse()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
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
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
};

struct ResourcePointer_1408E1D70
{
    Resource_14089C0D0* p;

    __forceinline ResourcePointer_1408E1D70(Resource_14089C0D0* q) : p(q) { if (q) _InterlockedExchangeAdd(&q->nRefs, 1); }
};

struct Object_1408E1A70
{
    ~Object_1408E1A70();   // 0x00000001408E1A70
};

inline void Load_1408E1D70(const OwnerRef_1408E1D70& tOwner, ResourceRef_1408E13E0 tResource, long long nFirst, long long nSecond)
{
    if (_InterlockedCompareExchange8(&tOwner.p->nState, 3, 2) == 2)
        sub_00000001408AA1F0(tOwner.p, tResource, nFirst, nSecond);
}

struct Lambda_1408E1D70
{
    OwnerRef_1408E1D70 tOwner;              // 0x00
    Shared_1408E1D70 tData;                 // 0x08
    ResourcePointer_1408E1D70 tResource;    // 0x18

    __forceinline Lambda_1408E1D70(const Lambda_1408E1D70& t, Resource_14089C0D0*& pResource) : tOwner(t.tOwner), tData(t.tData), tResource(pResource = t.tResource.p) {}
    __forceinline ~Lambda_1408E1D70() { ((Object_1408E1A70*)this)->~Object_1408E1A70(); }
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
    Resource_14089C0D0* pFound;
    Resource_14089C0D0*& pResource = pFound;
    Lambda_1408E1D70 tCopy(tLambda, pResource);
    Load_1408E1D70(tCopy.tOwner, pResource, tCopy.tData.p->nFirst, tCopy.tData.p->nSecond);
    Argument_1408E1D70 tKeep(tArgument);
    return true;
}
