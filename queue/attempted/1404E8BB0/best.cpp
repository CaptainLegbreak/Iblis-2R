// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404E8BB0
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

template <class T> struct SharedRef_1404E8BB0
{
    T* pObject;            // 0x00
    RefCount_1404E8BB0* pRefCount;   // 0x08

    SharedRef_1404E8BB0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404E8BB0(T* p, RefCount_1404E8BB0* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404E8BB0(const SharedRef_1404E8BB0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404E8BB0(SharedRef_1404E8BB0&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    // Inlined in the original; the compiler's own choice here is a call.
    __forceinline ~SharedRef_1404E8BB0()
    {
        RefCount_1404E8BB0* const p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        } 
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404E8BB0* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Animation_1404E8BB0
{
    char a00[0xA8];
    unsigned int nEntity;                      // 0xA8
};
typedef SharedRef_1404E8BB0<Animation_1404E8BB0> HandleB_1404E8BB0;
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Value_14050DDD0;
// The verified body of the assignment: the original's caller knows that it leaves the new animation alone.
namespace
{
// Assigns a handle from another: takes a strong reference when the target is still alive (the object is left null
// otherwise), then releases the reference the handle held before.
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};

struct RefCount_140170660
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    Atomic<long> nUses;    // 0x08
    Atomic<long> nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Handle_140170660
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_140170660& operator=(const Handle_140170660& tOther);
};

// 0x0000000140170660
__declspec(noinline) Handle_140170660& Handle_140170660::operator=(const Handle_140170660& tOther)
{
    RefCount_140170660* pRep = (RefCount_140170660*)tOther.pControl;
    void* pObj = tOther.pObject;
    if (pRep && !pRep->IncrefNz())
        pObj = nullptr;
    pObject = pObj;
    void* const* const ppControl = (void* const*)&pControl;
    RefCount_140170660* pOld = (RefCount_140170660*)*ppControl;
    pControl = pRep;
    if (pOld)
    {
        if (_InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
    return *this;
}
}
struct Node_14050DDD0
{
    Node_14050DDD0* pNext;                     // 0x00
    unsigned long long nKey;                   // 0x08
};
inline unsigned long long Hash_14050DDD0(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}
struct Map_14050DDD0
{
    unsigned long long nBuckets;               // 0x00
    Node_14050DDD0** ppBuckets;                // 0x08
    unsigned long long nSize;                  // 0x10
    float fMaxLoad;                            // 0x18

    __declspec(noalias) Value_14050DDD0* Get(const unsigned long long& nKey);   // 0x000000014050DDD0
    bool Contains(unsigned long long nKey) const
    {
        if (!ppBuckets)
            return false;
        Node_14050DDD0** ppLink = &ppBuckets[Hash_14050DDD0(nKey) & (nBuckets - 1)];
        for (Node_14050DDD0* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        return *ppLink != nullptr;
    }
};
struct Component_1404E84A0
{
    Map_14050DDD0 tMap;                        // 0x00
};
struct Registry_1404E8BB0;
enum class Entity_1404E8BB0 : unsigned int {};
Component_1404E84A0& sub_00000001404E84A0(Registry_1404E8BB0& tRegistry, const Entity_1404E8BB0 nEntity);   // 0x00000001404E84A0
// iblis: differs EnTT's registry and entity under names of this unit

// Puts the new animation under its key, when the old one's owner has that key.
inline void Replace(const Handle_14089E520& tOld, const unsigned long long nKey0, const HandleB_1404E8BB0& tNew)
{
    const unsigned long long nKey = nKey0;
    if (tOld.pObject)
    {
        void* const pRegistry = sub_000000014066B4D0();
        Map_14050DDD0& tMap = sub_00000001404E84A0(*static_cast<Registry_1404E8BB0*>(pRegistry), Entity_1404E8BB0(static_cast<Animation_1404E8BB0*>(tOld.pObject)->nEntity)).tMap;
        if (tMap.Contains(nKey))
            *reinterpret_cast<Handle_140170660*>(tMap.Get(nKey)) = reinterpret_cast<const Handle_140170660&>(tNew);
    }
}
// The function object that is called with a loaded animation.
struct Visitor_1404E8BB0
{
    Owner_1404EB430* pOwner;                   // 0x00
    unsigned long long nId;                    // 0x08
    unsigned long long nKey;                   // 0x10

    void sub_00000001404E8BB0(HandleB_1404E8BB0 tNew) const;
};

// Puts the loaded animation in the place of the one with its key.
// 0x00000001404E8BB0
void Visitor_1404E8BB0::sub_00000001404E8BB0(HandleB_1404E8BB0 tNew) const
{
    const unsigned long long nK = nKey;
    Handle_14089E520 tOld;
    const HandleB_1404E8BB0 t(tNew);
    Replace(*sub_00000001404EB430(pOwner, &tOld, nId, true, nullptr), nK, t);
}
