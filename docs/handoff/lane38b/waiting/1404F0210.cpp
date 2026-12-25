// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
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
struct SharedPtr_1400869B0;
// non-original: noalias on the callee, so that the object pointer read back is kept in a register
__declspec(noalias)  SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
static inline int Decrement(long* p)
{
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
struct Owner_1404EB430;
struct Handle_14089E520;
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared& operator=(Shared&& t)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&t));
        return *this;
    }
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        RefCount* const p = pCounts;
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};
#include "entt/entt.hpp"
struct Component_1405237C0
{
    bool bValue = true;
};
template<> template<> entt::storage_traits<entt::entity, Component_1405237C0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1405237C0>();   // 0x00000001405235B0
// iblis: differs EnTT's own name for it
template<> template<> Component_1405237C0& entt::basic_storage<entt::entity, Component_1405237C0>::emplace<>(const entt::entity nEntity);   // 0x00000001405237C0
// iblis: differs EnTT's own name for it
struct Animation_1404F0210
{
    char a00[0xA8];
    entt::entity nEntity;                      // 0xA8
};
struct Source_1404F0210
{
    char a00[0xD8];
    unsigned long long nId;                    // 0xD8
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001404F96E0(Owner_1404EB430* pOwner, Source_1404F0210* pSource);   // 0x00000001404F96E0
// The same reference as the look-up writes it; the original loads the result's address from rax.
struct Handle_14089E520
{
    void* pObject;                             // 0x00
    RefCount* pCounts;                         // 0x08

    Handle_14089E520() {}
    __forceinline ~Handle_14089E520()
    {
        RefCount* const p = pCounts;
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};
struct Owner_1404EB430
{
    char a00[1];
    __forceinline Shared<Animation_1404F0210> Find(const Source_1404F0210* pSource)
    {
        Shared<Animation_1404F0210> tObject;
        if (pSource)
{
            Handle_14089E520 tNew;
            sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(&tObject), reinterpret_cast<SharedPtr_1400869B0*>(sub_00000001404EB430(this, &tNew, pSource->nId, true, nullptr)));
        }
        return tObject;
    }
    void sub_00000001404F0210(Source_1404F0210* pSource, const bool& bValue);
};
// Marks the animation of a source with a flag, and takes the source off the waiting list.
// 0x00000001404F0210
void Owner_1404EB430::sub_00000001404F0210(Source_1404F0210* pSource, const bool& bValue)
{
    const Shared<Animation_1404F0210> t = Find(pSource);
    entt::registry& tRegistry = *static_cast<entt::registry*>(sub_000000014066B4D0());
    const entt::entity nEntity = t.pObject->nEntity; Component_1405237C0& tMark = tRegistry.emplace<Component_1405237C0>(nEntity);
    tMark.bValue = bValue;
    sub_00000001404F96E0(this, pSource);
}
