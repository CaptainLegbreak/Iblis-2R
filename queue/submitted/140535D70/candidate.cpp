// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them on.
#include <intrin.h>
#include <cstdint>
#include <tuple>
#include <vector>
#include <emmintrin.h>
namespace entt { enum class entity : std::uint32_t; }

struct First_140535D70 { void* p; };
struct Second_140535D70 { int aData[34]; };
struct Filter_14091A030;
void sub_000000014091A030(Filter_14091A030* pFilter);   // 0x000000014091A030

class Pool_14053AE70;
struct Registry_14053AE70
{
    Pool_14053AE70& Assure();   // 0x000000014053AE70
};

struct Delegate_14053B290
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

class Storage_14053B290
{
public:
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<char> aPayload;             // 0x38
    std::vector<Delegate_14053B290> aOnConstruct;   // 0x50
    std::vector<Delegate_14053B290> aOnDestroy;     // 0x68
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

inline void SetFlag_14053B290(unsigned int* pFlags, unsigned int nValue)
{
    if (*pFlags != nValue)
    {
        *pFlags = nValue;
        sub_000000014091A030((Filter_14091A030*)pFlags);
    }
}

struct Requirement_14053B290
{
    unsigned int nLevel;                    // 0x00
    bool bSet;                              // 0x04
};

struct Event_14053B290
{
    unsigned int** ppFlags;                 // 0x00
    Requirement_14053B290* pRequirement;    // 0x08
    unsigned int nEntity;                   // 0x10
};

struct Handler_14053B290
{
    unsigned int* pLevel;                   // 0x00
    Registry_14053AE70** ppRegistry;        // 0x08
    __declspec(noinline) void operator()(const Event_14053B290& tEvent) const;
};

// 0x000000014053B290
void Handler_14053B290::operator()(const Event_14053B290& tEvent) const
{
    const unsigned int nEntity = tEvent.nEntity;
    if (*pLevel < tEvent.pRequirement->nLevel)
        return;
    const bool bSet = tEvent.pRequirement->bSet;
    unsigned int* pFlags = *tEvent.ppFlags;
    if (bSet)
        SetFlag_14053B290(pFlags, *pFlags | 1);
    else
        SetFlag_14053B290(pFlags, *pFlags & ~1u);
    Registry_14053AE70* pRegistry = *ppRegistry;
    reinterpret_cast<Storage_14053B290&>(pRegistry->Assure()).Remove(pRegistry, nEntity);
}

struct Visit_140535D70 : Handler_14053B290
{
    void operator()(entt::entity nEntity, First_140535D70& tFirst, Second_140535D70& tSecond) const;
};

namespace std
{
inline void apply(Visit_140535D70& tVisit, std::tuple<entt::entity, First_140535D70&, Second_140535D70&>&& tPack)
{
    static_cast<const Handler_14053B290&>(tVisit)((const Event_14053B290&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140535D70
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140535D70, Second_140535D70>::each(Visit_140535D70) const;
