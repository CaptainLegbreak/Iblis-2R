// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

enum class Entity : unsigned int {};

struct RefCount
{
    virtual ~RefCount();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long n = nUses;
        while (n)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    bool TryAddUse()
    {
        long n;
        do
        {
            n = nUses;
            if (!n)
                return false;
        } while (_InterlockedCompareExchange(&nUses, n + 1, n) != n);
        return true;
    }
};
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        if (pCounts && Decrement(&pCounts->nUses) == 0)
        {
            RefCount* const p = pCounts;
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                pCounts->DeleteThis();
        }
    }
};
template <class T> struct Weak
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    __forceinline Shared<T> Lock() const
    {
        Shared<T> t;
        RefCount* const p = pCounts;
        if (p && p->TryAddUse())
        {
            t.pObject = pObject;
            t.pCounts = p;
        }
        return t;
    }
};
// The handle that any shared object can be put in.
struct SharedRef_1407B7CA0
{
    void* pObject;                          // 0x00
    RefCount* pControl;                     // 0x08

    __forceinline void Assign(const SharedRef_1407B7CA0& tOther)
    {
        void* p = tOther.pObject;
        if (tOther.pControl && !tOther.pControl->AddUse())
            p = nullptr;
        pObject = p;
        SetControl(tOther.pControl);
    }
    __forceinline void SetControl(RefCount* pNew)
    {
        RefCount* const pOld = pControl;
        pControl = pNew;
        Release(pOld);
    }
    static __forceinline void Release(RefCount* const p)
    {
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};
struct Object_1407B7A90;
struct Resource_1407B7A90
{
    char a00[0xC4];
    long nRefs;                             // 0xC4
    std::atomic<unsigned char> nState;      // 0xC8 (4: loaded)
};
struct ResourceRef_1407B7A90
{
    Resource_1407B7A90* p;                  // 0x00

    ResourceRef_1407B7A90(Resource_1407B7A90* t) : p(t)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ResourceRef_1407B7A90(const ResourceRef_1407B7A90&);
    ~ResourceRef_1407B7A90();
};
struct Manager_14080AFE0
{
    // noalias (non-original): link-time code generation knew that it keeps no pointer to its result.
    __declspec(noalias) Shared<Object_1407B7A90> sub_000000014080AFE0(ResourceRef_1407B7A90 tResource);   // 0x000000014080AFE0
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Registry_1407B7A90;
struct Listener_1407B7A90
{
    void (*pfnCall)(void* pContext, Registry_1407B7A90* pRegistry, unsigned int nEntity);
    void* pContext;
};
struct Pool_14053A7A0 : entt::basic_sparse_set<Entity>
{
    Listener_1407B7A90* pConstructBegin;    // 0x38
    Listener_1407B7A90* pConstructEnd;      // 0x40
    char a48[0x20];
    Listener_1407B7A90* pUpdateBegin;       // 0x68
    Listener_1407B7A90* pUpdateEnd;         // 0x70
};
struct Registry_1407B7A90
{
    Pool_14053A7A0& Assure();   // 0x000000014053A7A0
};
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nEntity);   // 0x00000001404CAC50
struct Registry_140511B90;
// noalias (non-original): link-time code generation knew that it leaves the caller's local alone.
__declspec(noalias) SharedRef_1407B7CA0* sub_00000001407B7CA0(Registry_140511B90* pRegistry, unsigned int nEntity);   // 0x00000001407B7CA0
struct Registry_140539110;
void sub_00000001407C2040(Registry_140539110* pRegistry, unsigned int nEntity);   // 0x00000001407C2040

struct Request_1407B7A90
{
    char a00[0xBC];
    bool bBC;                               // 0xBC
    Resource_1407B7A90* pResource;          // 0xC0
};
static __forceinline void Notify(Listener_1407B7A90* p, Listener_1407B7A90* const pEnd, Registry_1407B7A90* pRegistry, unsigned int nEntity)
{
    for (; p != pEnd; ++p)
        p->pfnCall(p->pContext, pRegistry, nEntity);
}

// Gives the entity its object once the resource is loaded; false while it still loads.
// 0x00000001407B7A90
bool sub_00000001407B7A90(Registry_1407B7A90* pRegistry, unsigned int nEntity, const Request_1407B7A90* pRequest)
{
    const bool bReady = pRequest->pResource->nState.load() == 4;
    if (!bReady)
        return bReady;
    const Shared<Object_1407B7A90> tObject = reinterpret_cast<Manager_14080AFE0*>(sub_00000001407EA880())->sub_000000014080AFE0(pRequest->pResource);
    if (tObject.pObject)
    {
        sub_00000001407B7CA0(reinterpret_cast<Registry_140511B90*>(pRegistry), nEntity)->Assign(reinterpret_cast<const SharedRef_1407B7CA0&>(tObject));
        if (pRequest->bBC)
        {
            Pool_14053A7A0* const pPool = &pRegistry->Assure();
            if (pPool->contains(static_cast<Entity>(nEntity)))
                Notify(pPool->pUpdateBegin, pPool->pUpdateEnd, pRegistry, nEntity);
            else
            {
                sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(pPool), static_cast<int>(nEntity));
                Notify(pPool->pConstructBegin, pPool->pConstructEnd, pRegistry, nEntity);
            }
        }
    }
    sub_00000001407C2040(reinterpret_cast<Registry_140539110*>(pRegistry), nEntity);
    return true;
}
