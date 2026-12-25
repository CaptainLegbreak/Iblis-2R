// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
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

    __forceinline void ReleaseUse() { if (_InterlockedExchangeAdd(&nUses, -1) == 1) { Destroy(); if (_InterlockedExchangeAdd(&nWeaks, -1) - 1 == 0) DeleteThis(); } }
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
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts) { if (pCounts && !pCounts->AddUse()) pObject = nullptr; }
    __forceinline ~Shared()
    {
        RefCount* const p = pCounts; if (p && Decrement(&p->nUses) == 0) { p->Destroy(); if (Decrement(&p->nWeaks) == 0) p->DeleteThis(); }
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

struct String_140064800
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (top bit: the characters are in the buffer below)
    char aBuffer[0x9B];                     // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800();
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline String_140064800::~String_140064800()
{
    if (!(nCapacity & 0x8000000000000000ull))
        { char* const p = pData; sub_0000000140B3AC60()->Free(p); }
}

struct Source_1408AD4E0;
struct Resource_1408AD340
{
    void Release();   // 0x00000001408AD340
};
struct ResourceRef_1407C3820
{
    Resource_1408AD340* p;                  // 0x00

    ~ResourceRef_1407C3820() { if (p) p->Release(); }
};
struct View_1408AD4E0
{
    char a00[0xA8];
    unsigned int nEntity;                   // 0xA8

    void SetSource(Source_1408AD4E0* const& pNew);   // 0x00000001408AD4E0
};
// The handle that any shared object can be put in.
struct Handle_140170660
{
    void* pObject;                          // 0x00
    RefCount* pControl;                     // 0x08

    Handle_140170660 Copy() const
    {
        Handle_140170660 t;
        t.pControl = pControl;
        t.pObject = pObject;
        if (t.pControl && !t.pControl->AddUse())
            t.pObject = nullptr;
        return t;
    }
    Handle_140170660& operator=(const Handle_140170660& tOther);
};
// Its body stands here because the original's callers know that it keeps no pointer to its argument.
// 0x0000000140170660
__declspec(noinline) Handle_140170660& Handle_140170660::operator=(const Handle_140170660& tOther)
{
    const Handle_140170660 tNew = tOther.Copy();
    pObject = tNew.pObject;
    void* const* const ppControl = reinterpret_cast<void* const*>(&pControl);
    RefCount* const pOld = static_cast<RefCount*>(*ppControl);
    pControl = tNew.pControl;
    if (pOld && Decrement(&pOld->nUses) == 0)
    {
        pOld->Destroy();
        if (Decrement(&pOld->nWeaks) == 0)
            pOld->DeleteThis();
    }
    return *this;
}
struct Component_1404E7DE0
{
    char a000[0x1B0];
    const char* szPath;                     // 0x1B0
    char a1B8[0xC0];
    Handle_140170660 tView;                 // 0x278
    char a288[8];

    void SetView(Shared<View_1408AD4E0> t) { tView = reinterpret_cast<const Handle_140170660&>(t); }
};
using Pool_14051EBB0 = entt::basic_storage<Entity, Component_1404E7DE0>;
struct Registry_14051EBB0
{
    __forceinline Component_1404E7DE0* TryGet(const Entity n)
    {
        Pool_14051EBB0* const p = &Assure();
        return p->contains(n) ? &p->get(n) : nullptr;
    }
    Pool_14051EBB0& Assure();   // 0x000000014051EBB0
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
ResourceRef_1407C3820 sub_00000001407BB360(Registry_14051EBB0* pRegistry, const unsigned int nEntity, const String_140064800& tPath);   // 0x00000001407BB360
// iblis: differs the definition reads the path through a view of its first two members and takes EnTT's own registry
struct Component_1404E7C70;
Component_1404E7C70* sub_00000001404E80B0(void* pSource, unsigned int nHandle);   // 0x00000001404E80B0
struct Registry_14051EDC0;
void sub_00000001404E8140(Registry_14051EDC0* pRegistry, unsigned int nEntity);   // 0x00000001404E8140
struct Record_1404C0080;
Record_1404C0080* sub_00000001404C0080(void* pSource, unsigned int nHandle);   // 0x00000001404C0080

static __forceinline ResourceRef_1407C3820 Open(Registry_14051EBB0* pRegistry, const Shared<View_1408AD4E0>& tView, const char* szPath)
{
    const String_140064800 tPath(szPath);
    return sub_00000001407BB360(pRegistry, tView.pObject->nEntity, tPath);
}
struct Target_1404E7DE0;
struct Capture_1404E7DE0
{
    Weak<Target_1404E7DE0> tOwner;          // 0x00
    unsigned int nEntity;                   // 0x10
};

// The view was made: if its owner still lives, hands it to the entity and opens the entity's texture for it.
// 0x00000001404E7DE0
void sub_00000001404E7DE0(const Capture_1404E7DE0* pThis, Shared<View_1408AD4E0> tView)
{
    if (const Shared<Target_1404E7DE0> tOwner = pThis->tOwner.Lock(); tOwner.pObject)
    {
        Registry_14051EBB0* const pRegistry = static_cast<Registry_14051EBB0*>(sub_000000014066B4D0());
        if (Component_1404E7DE0* const pComponent = pRegistry->TryGet(static_cast<Entity>(pThis->nEntity)))
        {
            pComponent->SetView(tView);
            {
                const ResourceRef_1407C3820 tResource = Open(pRegistry, tView, pComponent->szPath);
                if (tResource.p)
                {
                    reinterpret_cast<View_1408AD4E0*>(sub_00000001404E80B0(pRegistry, tView.pObject->nEntity))->SetSource(reinterpret_cast<Source_1408AD4E0* const&>(tResource.p));
                    sub_00000001404E8140(reinterpret_cast<Registry_14051EDC0*>(pRegistry), tView.pObject->nEntity);
                }
            }
            sub_00000001404C0080(pRegistry, pThis->nEntity);
        }
    }
}
