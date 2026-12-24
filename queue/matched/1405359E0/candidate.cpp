// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them on. The link saw the body of the visit (0x14053AB50), so it stands here too.
#include <intrin.h>
#include <cstdint>
#include <tuple>
#include <vector>

namespace entt { enum class entity : std::uint32_t; }

struct Flags_1405359E0 { void* p; };

struct Pool_14053AE70;
struct Registry_14053AE70
{
    void* pPools[3];                        // 0x00

    Pool_14053AE70& Assure();   // 0x000000014053AE70
};
struct Table_1409059F0;
void** sub_000000014053E110(Table_1409059F0* pPool, unsigned int nEntity);   // 0x000000014053E110

struct Requirement_14053AB50
{
    unsigned int nLevel;                    // 0x00
    bool bSet;                              // 0x04
};
struct Delegate_14053AB50
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};
struct Storage_14053AB50
{
    virtual void Slot0();
    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<Requirement_14053AB50> aPayload;   // 0x38
    std::vector<Delegate_14053AB50> aOnConstruct;  // 0x50
    std::vector<Delegate_14053AB50> aOnDestroy;    // 0x68
    std::vector<Delegate_14053AB50> aOnReplace;    // 0x80

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }
    bool Has(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aSparse.size() && aSparse[nPage] && (aSparse[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
    Requirement_14053AB50& Get(unsigned int nEntity) { return aPayload[aSparse[Page(nEntity)][Offset(nEntity)]]; }
    Requirement_14053AB50& Assign(void* pRegistry, unsigned int nEntity)
    {
        sub_000000014053E110(reinterpret_cast<Table_1409059F0*>(this), nEntity);
        for (auto&& tDelegate : aOnConstruct)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        return Get(nEntity);
    }
    Requirement_14053AB50& Replace(void* pRegistry, unsigned int nEntity)
    {
        Get(nEntity) = Requirement_14053AB50{};
        for (auto&& tDelegate : aOnReplace)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        return Get(nEntity);
    }
};
struct Watched_14053AB50
{
    char p00[4];
    unsigned char nKind;                    // 0x04
    int nId;                                // 0x08
};
struct Wanted_14053AB50
{
    int nId;                                // 0x00
    void* pFlags;                           // 0x08
    unsigned char nKind;                    // 0x10
    int nCount;                             // 0x14
    unsigned int nLevel;                    // 0x18
};
struct Event_14053AB50
{
    void** ppFlags;                         // 0x00
    Watched_14053AB50* pWatched;            // 0x08
    unsigned int nEntity;                   // 0x10
};
struct Handler_14053AB50
{
    Wanted_14053AB50* pWanted;              // 0x00
    Registry_14053AE70** ppRegistry;        // 0x08
    __declspec(noinline) void operator()(const Event_14053AB50& tEvent) const;
};

// 0x000000014053AB50
void Handler_14053AB50::operator()(const Event_14053AB50& tEvent) const
{
    const unsigned int nEntity = tEvent.nEntity;
    if (*tEvent.ppFlags != pWanted->pFlags)
        return;
    Watched_14053AB50* pWatched = tEvent.pWatched;
    if (pWatched->nId != pWanted->nId)
        return;
    Registry_14053AE70* pRegistry = *ppRegistry;
    Storage_14053AB50& tPool = reinterpret_cast<Storage_14053AB50&>(pRegistry->Assure());
    Requirement_14053AB50& tRequirement = tPool.Has(nEntity) ? tPool.Replace(pRegistry, nEntity) : tPool.Assign(pRegistry, nEntity);
    tRequirement.nLevel = pWanted->nLevel;
    tRequirement.bSet = pWanted->nKind == pWatched->nKind;
}

struct Visit_1405359E0 : Handler_14053AB50
{
    void operator()(entt::entity nEntity, Watched_14053AB50& tWatched, Flags_1405359E0& tFlags) const;
};

namespace std
{
inline void apply(Visit_1405359E0& tVisit, std::tuple<entt::entity, Watched_14053AB50&, Flags_1405359E0&>&& tPack)
{
    static_cast<const Handler_14053AB50&>(tVisit)((const Event_14053AB50&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001405359E0
template void entt::basic_view<entt::entity, entt::exclude_t<>, Watched_14053AB50, Flags_1405359E0>::each(Visit_1405359E0) const;
