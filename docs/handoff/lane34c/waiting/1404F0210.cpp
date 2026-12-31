// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404F0210
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses; // 0x08
    long nWeaks;   // 0x0C

    bool IncrementIfNonZero()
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
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef_1404F0210
{
    T* pObject;            // 0x00
    RefCount_1404F0210* pRefCount;   // 0x08

    SharedRef_1404F0210() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404F0210(T* p, RefCount_1404F0210* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404F0210(const SharedRef_1404F0210& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404F0210(SharedRef_1404F0210&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_1404F0210()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1404F0210* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef_1404F0210& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1404F0210* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef_1404F0210& operator=(SharedRef_1404F0210&& o)
    {
        SharedRef_1404F0210 t(static_cast<SharedRef_1404F0210&&>(o));
        Swap(t);
        return *this;
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404F0210* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Animation_1404F0210
{
    char a00[0xA8];
    unsigned int nEntity;                      // 0xA8
};
typedef SharedRef_1404F0210<Animation_1404F0210> HandleB_1404F0210;
struct Unused_4 { int n; Unused_4() {} };
struct Unused_5 { void* n; Unused_5() {} };
struct Empty_4 {};
struct Source_1404F0210
{
    char a00[0xD8];
    unsigned long long nId;                    // 0xD8
};
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pContext);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Listener_1404F0210
{
    void (*pfnCall)(void* pContext, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pContext;                                                           // 0x08
};
struct Listeners_1404F0210 { Listener_1404F0210* pBegin; Listener_1404F0210* pEnd; Listener_1404F0210* begin() const { return pBegin; } Listener_1404F0210* end() const { return pEnd; } };
struct Pool_1405235B0
{
    void Publish(void* pRegistry, unsigned int nEntity)
    {
        for (Listener_1404F0210 *p = pBegin, *pLast = pEnd; p != pLast; ++p)
            p->pfnCall(p->pContext, pRegistry, nEntity);
    }
    char a00[0x8];
    unsigned int** ppPages;                    // 0x08
    char a10[0x28];
    bool* pValues;                             // 0x38
    char a40[0x10];
    union { struct { Listener_1404F0210* pBegin; Listener_1404F0210* pEnd; }; Listeners_1404F0210 tListeners; };

    void* sub_00000001405237C0(unsigned int nEntity);   // 0x00000001405237C0
    bool& Get(unsigned int nEntity) { return pValues[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]]; }
    unsigned int Index(unsigned int nEntity) const { return ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]; }
};
__forceinline void Assign(bool& bSlot, const bool& bValue) { bSlot = bValue; }
__forceinline void Add(Pool_1405235B0& tPool, unsigned int nEntity) { tPool.sub_00000001405237C0(nEntity); }
struct Registry_1405235B0
{
    Pool_1405235B0& Assure();   // 0x00000001405235B0

    void Emplace(const unsigned int nEntity, const bool& bValue)
    {
        Pool_1405235B0& tPool = Assure();
        tPool.sub_00000001405237C0(nEntity);
        const Listeners_1404F0210& tAll = (const Listeners_1404F0210&)tPool.pBegin;
        for (const Listener_1404F0210& t : tAll)
            t.pfnCall(t.pContext, this, nEntity);
        tPool.Get(nEntity) = bValue;
    }
};
// The animation that a source plays now.
inline HandleB_1404F0210 GetAnimation(Owner_1404EB430* const& pOwner, const Source_1404F0210* const& pSource)
{
    HandleB_1404F0210 t;
    if (pSource)
    {
        Handle_14089E520 tNew;
        sub_00000001400869B0((SharedPtr_1400869B0*)&t, (SharedPtr_1400869B0*)sub_00000001404EB430(pOwner, &tNew, pSource->nId, true, nullptr));
    }
    return t;
}
void sub_00000001404F96E0(Owner_1404EB430* pOwner, Source_1404F0210* pSource);   // 0x00000001404F96E0

// Marks the animation of a source with a flag, and takes the source off the waiting list.
// 0x00000001404F0210
void sub_00000001404F0210(Owner_1404EB430* pOwner, Source_1404F0210* pSource, const bool& bValue)
{
    const HandleB_1404F0210 t = GetAnimation(pOwner, pSource);
    static_cast<Registry_1405235B0*>(sub_000000014066B4D0())->Emplace(t.pObject->nEntity, bValue);
    sub_00000001404F96E0(pOwner, pSource);
}
