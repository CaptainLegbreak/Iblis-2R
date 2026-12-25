extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_140500D70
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

struct Owner_1404EB430;
struct Handle_14089E520;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
__declspec(noalias) Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
template <class T> struct SharedRef_140500D70
{
    T* pObject;            // 0x00
    RefCount_140500D70* pRefCount;   // 0x08

    // The handle that the look-up by id gives.
    SharedRef_140500D70(Owner_1404EB430* pOwner, unsigned long long nId) { sub_00000001404EB430(pOwner, reinterpret_cast<Handle_14089E520*>(this), nId, true, nullptr); }
    SharedRef_140500D70() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_140500D70(T* p, RefCount_140500D70* c) : pObject(p), pRefCount(c) {}
    SharedRef_140500D70(const SharedRef_140500D70& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_140500D70(SharedRef_140500D70&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_140500D70()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_140500D70* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_140500D70* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Animation_140500D70
{
    char a00[0xA8];
    unsigned int nEntity;                      // 0xA8
};
typedef SharedRef_140500D70<Animation_140500D70> HandleB_140500D70;
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Value_14050DDD0;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Object_14050F760
{
    Object_14050F760* pNext;                   // 0x00
    unsigned long long nKey;                   // 0x08
    void* pObject;                             // 0x10
    void* pRefCount;                           // 0x18

    Object_14050F760* ReleaseShared();   // 0x000000014050F760
};
inline unsigned long long Hash_140500D70(unsigned long long n)
{
    n ^= n >> 33;
    n *= 0xff51afd7ed558ccdull;
    n ^= n >> 33;
    n *= 0xc4ceb9fe1a85ec53ull;
    n ^= n >> 33;
    return n;
}
struct Map_140500D70
{
    unsigned long long nBuckets;               // 0x00
    Object_14050F760** ppBuckets;              // 0x08
    unsigned long long nSize;                  // 0x10

    void Erase(const unsigned long long nKey)
    {
        const struct { unsigned long long nCount; Object_14050F760** pp; } v = { nBuckets, ppBuckets };
        if (!v.pp)
            return;
        Object_14050F760** ppSlot = &v.pp[Hash_140500D70(nKey) & (v.nCount - 1)];
        Object_14050F760** ppLink = ppSlot;
        for (Object_14050F760* p = *ppLink; p && nKey != p->nKey; p = p->pNext)
            ppLink = &p->pNext;
        Object_14050F760* const pFound = *ppLink;
        if (!pFound)
            return;
        for (Object_14050F760* p = *ppSlot; p;)
        {
            Object_14050F760* const pNext = p->pNext;
            if (p == pFound)
            {
                p->ReleaseShared();
                sub_0000000140B3AC60()->Free(p);
                *ppSlot = pNext;
                --nSize;
                return;
            }
            ppSlot = &p->pNext;
            p = pNext;
        }
    }
};
struct Component_1404E8DB0
{
    Map_140500D70 tMap;                                // 0x00
};
struct Registry_14051FC10;
enum class Entity : unsigned int {};
Component_1404E8DB0* sub_00000001404E8DB0(Registry_14051FC10* pRegistry, Entity nEntity);   // 0x00000001404E8DB0
void sub_00000001404F2780(Owner_1404EB430* pOwner, HandleB_140500D70 tAnimation);   // 0x00000001404F2780

inline void Start(Owner_1404EB430* pOwner, const HandleB_140500D70& tAnimation) { sub_00000001404F2780(pOwner, tAnimation); }

// The function object that is called for each id.
struct Visitor_140500D70
{
    const bool* pbRemove;                      // 0x00
    Owner_1404EB430* pOwner;                   // 0x08
    const HandleB_140500D70* pAnimation;               // 0x10

    void sub_0000000140500D70(unsigned long long nId, const unsigned long long& nOther) const;
};

// Takes the id out of the animation's map, or starts the animation of that id, unless it is the other one.
// 0x0000000140500D70
void Visitor_140500D70::sub_0000000140500D70(unsigned long long nId, const unsigned long long& nOther) const
{
    if (!nId || nId == nOther)
        return;
    if (*pbRemove)
    {
        const HandleB_140500D70& tAnimation = *pAnimation;
        void* const pRegistry = sub_000000014066B4D0();
        Component_1404E8DB0* const p = sub_00000001404E8DB0(static_cast<Registry_14051FC10*>(pRegistry), Entity(tAnimation.pObject->nEntity));
        if (p)
            p->tMap.Erase(nId);
    }
    else
    {
        const HandleB_140500D70 tFound(pOwner, nId);
        if (tFound.pObject)
            Start(pOwner, tFound);
    }
}
