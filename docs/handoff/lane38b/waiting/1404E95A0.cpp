// iblis: std:c++17
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404E95A0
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

template <class T> struct SharedRef_1404E95A0
{
    T* pObject;            // 0x00
    RefCount_1404E95A0* pRefCount;   // 0x08

    SharedRef_1404E95A0() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404E95A0(T* p, RefCount_1404E95A0* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404E95A0(const SharedRef_1404E95A0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404E95A0(SharedRef_1404E95A0&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    // Inlined in the original; the compiler's own choice here is a call.
    __forceinline ~SharedRef_1404E95A0()
    {
        RefCount_1404E95A0* const p = pRefCount;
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
    RefCount_1404E95A0* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Animation_1404E95A0
{
    char a00[0xA8];
    unsigned int nEntity;                      // 0xA8
};
typedef SharedRef_1404E95A0<Animation_1404E95A0> HandleB_1404E95A0;
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001404E8E20(int nUnused0, const Handle_14089E520& tAnimation, unsigned long long nIndex, HandleB_1404E95A0 tNew, void* pContext);   // 0x00000001404E8E20
struct Listener_1404E95A0
{
    void (*pfnCall)(void* pContext, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pContext;                                                           // 0x08
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nEntity);   // 0x00000001404CAC50
struct Pool_140520030
{
    char a00[0x38];
    Listener_1404E95A0* pBegin;                // 0x38
    Listener_1404E95A0* pEnd;                  // 0x40
};
struct Registry_140520030
{
    Pool_140520030& Assure();   // 0x0000000140520030

    void Emplace(unsigned int nEntity)
    {
        Pool_140520030& tPool = Assure();
        sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(&tPool), (int)nEntity);
        Listener_1404E95A0* const pEnd = tPool.pEnd;
        for (Listener_1404E95A0* p = tPool.pBegin; p != pEnd; ++p)
            p->pfnCall(p->pContext, this, nEntity);
    }
};
// The function object that is called with a loaded animation.
struct Visitor_1404E95A0
{
    Owner_1404EB430* pOwner;                   // 0x00
    unsigned long long nId;                    // 0x08
    unsigned int nIndex;                       // 0x10
    void* pContext;                            // 0x18

    void sub_00000001404E95A0(HandleB_1404E95A0 tNew) const;
};

// Puts the loaded animation in its place among the animations of its owner, and marks it.
// 0x00000001404E95A0
void Visitor_1404E95A0::sub_00000001404E95A0(HandleB_1404E95A0 tNew) const
{
    {
        void* const pLoadContext = pContext;
        Handle_14089E520 tOld;
        // the first argument is one that the callee never reads; its value is not known
        sub_00000001404E8E20(0, *sub_00000001404EB430(pOwner, &tOld, nId, true, nullptr), nIndex, tNew, pLoadContext);
    }
    void* const pRegistry = sub_000000014066B4D0();
    static_cast<Registry_140520030*>(pRegistry)->Emplace(tNew.pObject->nEntity);
}
