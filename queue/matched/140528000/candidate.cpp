// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

// The visit's body, which the link saw.
// When the state's kind (3 and 5 are one group, the rest the other) changed or was never applied: sets or clears bit 9
// of the flags on every entity in the matching list, notifying each change, and records the kind as applied.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedDecrement)
enum class Entity : unsigned int {};
struct Component_1404EDD10;
struct Registry_1404CC7E0;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

struct EntityList_140546C70
{
    char aPad00[0x10];
    Entity* pData;                          // 0x10
    unsigned long long nCount;              // 0x18
};

inline int Decrement_140546C70(long volatile* pCount)
{
    const int nOld = _InterlockedExchangeAdd(pCount, -1);
    return nOld - 1;
}
struct RefCount_140546C70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

template <class T>
struct SharedPtr_140546C70
{
    T* pObject;                             // 0x00
    RefCount_140546C70* pRep;               // 0x08
    ~SharedPtr_140546C70()
    {
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            RefCount_140546C70* p = pRep;
            p->Destroy();
            if (Decrement_140546C70(&p->nWeaks) == 0)
                pRep->DeleteThis();
        }
    }
    T* operator->() const { return pObject; }
    explicit operator bool() const { return pObject != nullptr; }
};

struct Source_140546C70
{
    SharedPtr_140546C70<EntityList_140546C70> Find(void* pKey, bool bCreate, int nUnused);   // 0x00000001404EB430
};

struct Kind_140546C70
{
    char aPad00[0xC];
    int nKind;                              // 0x0C
};

struct Info_140546C70
{
    void* pKey;                             // 0x00
    Kind_140546C70* pKind;                  // 0x08
};

struct Applied_140546C70
{
    bool bApplied;                          // 0x00
    bool bGroup;                            // 0x01
};

struct Event_140546C70
{
    void* pUnused;                          // 0x00
    Info_140546C70* pInfo;                  // 0x08
    Applied_140546C70* pApplied;            // 0x10
};

struct Context_140546C70
{
    Registry_1404CC7E0* pRegistry;          // 0x00
};

inline void SetFlag_140546C70(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_00000001408A8A20(reinterpret_cast<Filter_1408A8A20*>(pFlags));
    }
}

struct Handler_140546C70
{
    Source_140546C70* pSource;              // 0x00
    Context_140546C70** ppContext;          // 0x08
    __declspec(noinline) void operator()(const Event_140546C70& tEvent) const;
};

// 0x0000000140546C70
void Handler_140546C70::operator()(const Event_140546C70& tEvent) const
{
    Info_140546C70* pInfo = tEvent.pInfo;
    Applied_140546C70* pApplied = tEvent.pApplied;
    if (!pInfo->pKind)
        return;
    const int nKind = pInfo->pKind->nKind;
    const bool bGroup = nKind != 3 && nKind != 5;
    if (pApplied->bGroup == bGroup && pApplied->bApplied)
        return;
    // non-original: 0 stands for the last argument, which the original leaves out; its value isn't known.
    SharedPtr_140546C70<EntityList_140546C70> pList = pSource->Find(pInfo->pKey, true, 0);
    if (pList)
    {
        for (Entity* p = pList->pData, *pEnd = pList->pData + pList->nCount; p != pEnd; ++p)
        {
            Component_1404EDD10* pComponent = sub_00000001404EDD10((*ppContext)->pRegistry, *p);
            if (pComponent)
            {
                unsigned int* pFlags = *reinterpret_cast<unsigned int**>(pComponent);
                if (bGroup)
                    SetFlag_140546C70(pFlags, *pFlags | 0x200);
                else
                    SetFlag_140546C70(pFlags, *pFlags & ~0x200u);
            }
        }
        pApplied->bGroup = bGroup;
        pApplied->bApplied = true;
    }
}

struct First_140528000
{
    char a00[0x2];
};
struct Second_140528000
{
    int a00[0x4];
};
struct Third_140528000
{
    int a00[0x34];
};

struct Visit_140528000
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140528000& tFirst, Second_140528000& tSecond, Third_140528000& tThird) const;
};

namespace std
{
inline void apply(Visit_140528000& tVisit, std::tuple<entt::entity, First_140528000&, Second_140528000&, Third_140528000&>&& tPack)
{
    reinterpret_cast<const Handler_140546C70&>(tVisit).operator()((const Event_140546C70&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140528000
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140528000, Second_140528000, Third_140528000>::each(Visit_140528000) const;
