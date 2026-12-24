// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them on. The link saw the body of the visit (0x1404CC2B0), so it stands here too.
#include <intrin.h>
#include <cstdint>
#include <tuple>
#include <vector>

namespace entt { enum class entity : std::uint32_t; }

struct Flags_1404C7140 { void* p; };

struct Pool_1404CC5D0;
struct Registry_1404CC5D0
{
    void* pPools[3];                        // 0x00

    Pool_1404CC5D0& Assure();   // 0x00000001404CC5D0
};
struct Table_1408943E0;
void** sub_00000001404CF870(Table_1408943E0* pPool, unsigned int nEntity);   // 0x00000001404CF870

struct Requirement_1404CC2B0
{
    unsigned int nLevel;                    // 0x00
    bool bSet;                              // 0x04
};
struct Delegate_1404CC2B0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};
struct Storage_1404CC2B0
{
    virtual void Slot0();
    std::vector<unsigned int*> aSparse;     // 0x08
    std::vector<unsigned int> aPacked;      // 0x20
    std::vector<Requirement_1404CC2B0> aPayload;   // 0x38
    std::vector<Delegate_1404CC2B0> aOnConstruct;  // 0x50
    std::vector<Delegate_1404CC2B0> aOnDestroy;    // 0x68
    std::vector<Delegate_1404CC2B0> aOnReplace;    // 0x80

    static unsigned long long Page(unsigned int nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(unsigned int nEntity) { return nEntity & 0xFF; }
    bool Has(unsigned int nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < aSparse.size() && aSparse[nPage] && (aSparse[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
    Requirement_1404CC2B0& Get(unsigned int nEntity) { return aPayload[aSparse[Page(nEntity)][Offset(nEntity)]]; }
    Requirement_1404CC2B0& Assign(void* pRegistry, unsigned int nEntity)
    {
        sub_00000001404CF870(reinterpret_cast<Table_1408943E0*>(this), nEntity);
        for (auto&& tDelegate : aOnConstruct)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        return Get(nEntity);
    }
    Requirement_1404CC2B0& Replace(void* pRegistry, unsigned int nEntity)
    {
        Get(nEntity) = Requirement_1404CC2B0{};
        for (auto&& tDelegate : aOnReplace)
            tDelegate.pFn(tDelegate.pInstance, pRegistry, nEntity);
        return Get(nEntity);
    }
};
struct Watched_1404CC2B0
{
    char p00[4];
    unsigned char nKind;                    // 0x04
    int nId;                                // 0x08
};
struct Wanted_1404CC2B0
{
    int nId;                                // 0x00
    void* pFlags;                           // 0x08
    unsigned char nKind;                    // 0x10
    int nCount;                             // 0x14
    unsigned int nLevel;                    // 0x18
};
struct Event_1404CC2B0
{
    void** ppFlags;                         // 0x00
    Watched_1404CC2B0* pWatched;            // 0x08
    unsigned int nEntity;                   // 0x10
};
struct Handler_1404CC2B0
{
    Wanted_1404CC2B0* pWanted;              // 0x00
    Registry_1404CC5D0** ppRegistry;        // 0x08
    __declspec(noinline) void operator()(const Event_1404CC2B0& tEvent) const;
};

// 0x00000001404CC2B0
void Handler_1404CC2B0::operator()(const Event_1404CC2B0& tEvent) const
{
    const unsigned int nEntity = tEvent.nEntity;
    if (*tEvent.ppFlags != pWanted->pFlags)
        return;
    Watched_1404CC2B0* pWatched = tEvent.pWatched;
    if (pWatched->nId != pWanted->nId)
        return;
    Registry_1404CC5D0* pRegistry = *ppRegistry;
    Storage_1404CC2B0& tPool = reinterpret_cast<Storage_1404CC2B0&>(pRegistry->Assure());
    Requirement_1404CC2B0& tRequirement = tPool.Has(nEntity) ? tPool.Replace(pRegistry, nEntity) : tPool.Assign(pRegistry, nEntity);
    tRequirement.nLevel = pWanted->nLevel;
    tRequirement.bSet = pWanted->nKind == pWatched->nKind;
}

struct Visit_1404C7140 : Handler_1404CC2B0
{
    void operator()(entt::entity nEntity, Watched_1404CC2B0& tWatched, Flags_1404C7140& tFlags) const;
};

namespace std
{
inline void apply(Visit_1404C7140& tVisit, std::tuple<entt::entity, Watched_1404CC2B0&, Flags_1404C7140&>&& tPack)
{
    static_cast<const Handler_1404CC2B0&>(tVisit)((const Event_1404CC2B0&)tPack);
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001404C7140
template void entt::basic_view<entt::entity, entt::exclude_t<>, Watched_1404CC2B0, Flags_1404C7140>::each(Visit_1404C7140) const;
