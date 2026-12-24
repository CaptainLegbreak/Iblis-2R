// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them on.
#include <intrin.h>
#include <cstdint>
#include <tuple>
#include <vector>
#include <emmintrin.h>
namespace entt { enum class entity : std::uint32_t; }

struct First_1404C74D0 { void* p; };
struct Second_1404C74D0 { int aData[34]; };
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

class Pool_1404CC5D0;
struct Registry_1404CC5D0
{
    Pool_1404CC5D0& Assure();   // 0x00000001404CC5D0
};

struct Delegate_1404CC9F0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

class Storage_1404CC9F0
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<char> aPayload;             // 0x38
    std::vector<Delegate_1404CC9F0> aOnConstruct;   // 0x50
    std::vector<Delegate_1404CC9F0> aOnDestroy;     // 0x68
    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }
    void Erase(unsigned int nEntity)
    {
        unsigned int& nSlot = aSparse[Page(nEntity)][Offset(nEntity)];
        const unsigned int nPosition = nSlot;
        const unsigned int nLast = aPacked.back();
        unsigned int& nOther = aSparse[Page(nLast)][Offset(nLast)];
        nOther = (unsigned int)nPosition;
        aPacked[nPosition] = nLast;
        nSlot = 0xFFFFF;
        aPacked.pop_back();
        SwapAndPop(nPosition);
    }
    void Remove(void* pRegistry, unsigned int nEntity)
    {
        for (auto&& tDelegate : aOnDestroy)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        Erase(nEntity);
    }
};

inline void SetFlag_1404CC9F0(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_00000001408A8A20((Filter_1408A8A20*)pFlags);
    }
}

struct Requirement_1404CC9F0
{
    unsigned int nLevel;                    // 0x00
    bool bSet;                              // 0x04
};

struct Event_1404CC9F0
{
    unsigned int** ppFlags;                 // 0x00
    Requirement_1404CC9F0* pRequirement;    // 0x08
    unsigned int nEntity;                   // 0x10
};

struct Handler_1404CC9F0
{
    unsigned int* pLevel;                   // 0x00
    Registry_1404CC5D0** ppRegistry;        // 0x08
    __declspec(noinline) void operator()(const Event_1404CC9F0& tEvent) const;
};

// 0x00000001404CC9F0
void Handler_1404CC9F0::operator()(const Event_1404CC9F0& tEvent) const
{
    const unsigned int nEntity = tEvent.nEntity;
    if (*pLevel < tEvent.pRequirement->nLevel)
        return;
    const bool bSet = tEvent.pRequirement->bSet;
    unsigned int* pFlags = *tEvent.ppFlags;
    if (bSet)
        SetFlag_1404CC9F0(pFlags, *pFlags | 1);
    else
        SetFlag_1404CC9F0(pFlags, *pFlags & ~1u);
    Registry_1404CC5D0* pRegistry = *ppRegistry;
    reinterpret_cast<Storage_1404CC9F0&>(pRegistry->Assure()).Remove(pRegistry, nEntity);
}

struct Visit_1404C74D0 : Handler_1404CC9F0
{
    void operator()(entt::entity nEntity, First_1404C74D0& tFirst, Second_1404C74D0& tSecond) const;
};

namespace std
{
inline void apply(Visit_1404C74D0& tVisit, std::tuple<entt::entity, First_1404C74D0&, Second_1404C74D0&>&& tPack)
{
    static_cast<const Handler_1404CC9F0&>(tVisit)((const Event_1404CC9F0&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001404C74D0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1404C74D0, Second_1404C74D0>::each(Visit_1404C74D0) const;
