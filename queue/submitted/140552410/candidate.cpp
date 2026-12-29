// iblis: std:c++17
// Visits every entity that has both components and isn't excluded, handing on the registry and the visitor's argument.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140527BC0
{
    int a00[0x18];
};
struct Second_140527BC0
{
    int a00[0x4];
};
struct Without0_140527BC0 {};

struct Visit_140527BC0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140527BC0& tFirst, Second_140527BC0& tSecond) const;   // 0x0000000140503920
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

template<> template<> void entt::basic_view<entt::entity, entt::exclude_t<Without0_140527BC0>, First_140527BC0, Second_140527BC0>::each(Visit_140527BC0) const;   // 0x0000000140527BC0

using PoolFirst_140552410 = entt::storage_traits<entt::entity, First_140527BC0>::storage_type;
using PoolSecond_140552410 = entt::storage_traits<entt::entity, Second_140527BC0>::storage_type;
using PoolWithout_140552410 = entt::storage_traits<entt::entity, Without0_140527BC0>::storage_type;
// One registry: each pool getter keeps the class it was verified under.
struct Registry_140511600
{
    PoolSecond_140552410& Assure();   // 0x0000000140511600
};
struct Registry_140173C70
{
    PoolWithout_140552410& sub_000000014051F5E0();   // 0x000000014051F5E0
};
struct Registry_140511810
{
    PoolFirst_140552410& Assure();   // 0x0000000140511810
    PoolSecond_140552410& AssureSecond() { return reinterpret_cast<Registry_140511600*>(this)->Assure(); }
    PoolWithout_140552410& AssureWithout() { return reinterpret_cast<Registry_140173C70*>(this)->sub_000000014051F5E0(); }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_00000001405057E0();   // 0x00000001405057E0
// iblis: differs the callee never reads its parameter, and the value given here isn't known

struct World_140552410
{
    char pad00[0x70];
    Registry_140511810* pRegistry;             // 0x70
};
struct Owner_140552410
{
    void* pUnk00;                           // 0x00
    void* pArgument;                        // 0x08
};

using ViewType_140552410 = entt::basic_view<entt::entity, entt::exclude_t<Without0_140527BC0>, First_140527BC0, Second_140527BC0>;
using Set_140552410 = entt::basic_sparse_set<entt::entity>;

// The view's own layout, filled pool by pool: the two components, the excluded one, then the smaller of the two.
struct View_140552410
{
    std::tuple<PoolFirst_140552410*, PoolSecond_140552410*> tPools;   // 0x00
    const PoolWithout_140552410* pFilter;                             // 0x10
    const Set_140552410* pSmallest;                                   // 0x18

    View_140552410(PoolFirst_140552410* pFirst, PoolSecond_140552410* pSecond) : tPools(pFirst, pSecond) {}
    const ViewType_140552410& Get() const { return *reinterpret_cast<const ViewType_140552410*>(this); }
};

// 0x0000000140552410
bool sub_0000000140552410(const Owner_140552410* pThis)
{
    void* const pArgument = pThis->pArgument;
    World_140552410* const pWorld = static_cast<World_140552410*>(sub_000000014066B4D0());
    Registry_140511810& tRegistry = *pWorld->pRegistry;
    PoolFirst_140552410* const pFirst = &tRegistry.Assure();
    PoolSecond_140552410* const pSecond = &tRegistry.AssureSecond();
    View_140552410 tView(pFirst, pSecond);
    tView.pFilter = &tRegistry.AssureWithout();
    const std::initializer_list<const Set_140552410*> tSets = { pFirst, pSecond };
    tView.pSmallest = (std::min)(tSets, [](const auto* a, const auto* b) { return a->size() < b->size(); });
    tView.Get().each(Visit_140527BC0{ &pWorld->pRegistry, pArgument });
    sub_00000001405057E0();
    return true;
}
