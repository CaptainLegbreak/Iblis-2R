extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404FF8E0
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

template <class T> struct SharedRef_1404FF8E0
{
    T* pObject;            // 0x00
    RefCount_1404FF8E0* pRefCount;   // 0x08

    SharedRef_1404FF8E0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404FF8E0(T* p, RefCount_1404FF8E0* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404FF8E0(const SharedRef_1404FF8E0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404FF8E0(SharedRef_1404FF8E0&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_1404FF8E0()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1404FF8E0* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef_1404FF8E0& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1404FF8E0* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef_1404FF8E0& operator=(SharedRef_1404FF8E0&& o)
    {
        SharedRef_1404FF8E0 t(static_cast<SharedRef_1404FF8E0&&>(o));
        Swap(t);
        return *this;
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404FF8E0* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Animation_1404FF8E0;
typedef SharedRef_1404FF8E0<Animation_1404FF8E0> HandleB_1404FF8E0;
struct Details_1404FF8E0
{
    char a00[0x50];
    char a50[0x8];                             // 0x50
    bool b58;                                  // 0x58
};
struct Source_1404FF8E0
{
    int nKind;                                 // 0x00
    char a04[0xC];
    Details_1404FF8E0* pDetails;                       // 0x10
    char a18[0xC0];
    unsigned long long nId;                    // 0xD8

    char* GetPart() const { return nKind == 3 && pDetails && pDetails->b58 ? pDetails->a50 : nullptr; }
};
struct Unused_4 { int n; Unused_4() {} };
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known: the source is inferred from the registers.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct World_1404DD910;
void sub_00000001404DD910(Owner_1404EB430* pOwner, HandleB_1404FF8E0 tAnimation, World_1404DD910* pWorld, Source_1404FF8E0* pSource);   // 0x00000001404DD910

// The animation that a source plays now.
inline HandleB_1404FF8E0 GetAnimation(Owner_1404EB430* pOwner, const Source_1404FF8E0* pSource)
{
    HandleB_1404FF8E0 t;
    {
        Handle_14089E520 tNew;
        sub_00000001400869B0((SharedPtr_1400869B0*)&t, (SharedPtr_1400869B0*)sub_00000001404EB430(pOwner, &tNew, pSource->nId, true, (void*)pSource));
    }
    return t;
}
inline void Apply(Owner_1404EB430* pOwner, const HandleB_1404FF8E0& tAnimation, World_1404DD910* pWorld, Source_1404FF8E0* pSource) { sub_00000001404DD910(pOwner, tAnimation, pWorld, pSource); }
struct Event_1404FF8E0
{
    void* p00;                                 // 0x00
    Source_1404FF8E0* pSource;                         // 0x08
};
// The function object that is called for each source.
struct Visitor_1404FF8E0
{
    Owner_1404EB430* pOwner;                   // 0x00
    World_1404DD910** ppWorld;                 // 0x08

    void sub_00000001404FF8E0(void* pUnused1, const Event_1404FF8E0& tEvent) const;
};

// Puts the animation that a source plays on its part, when it has one.
// 0x00000001404FF8E0
void Visitor_1404FF8E0::sub_00000001404FF8E0(void* pUnused1, const Event_1404FF8E0& tEvent) const
{
    Source_1404FF8E0* const pSource = tEvent.pSource;
    if (pSource && pSource->GetPart())
    {
        const HandleB_1404FF8E0 t = GetAnimation(pOwner, pSource);
        Apply(pOwner, t, *ppWorld, pSource);
    }
}
