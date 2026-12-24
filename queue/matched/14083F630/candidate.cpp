// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: marks every entity whose id is the one asked for.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14083F630
{
    unsigned long long nId;                 // 0x00
};
struct Tag_14083F630 {};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Pool_14053A5B0;
struct Registry_14053A5B0
{
    Pool_14053A5B0& Assure();   // 0x000000014053A5B0
};
// The mark's pool: the sparse set, then who is told about new ones.
struct Storage_14083F630 : entt::basic_sparse_set<entt::entity>
{
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x38
};

struct Visit_14083F630
{
    const unsigned long long& nId;          // 0x00

    void operator()(entt::entity nEntity, const Component_14083F630& tComponent) const
    {
        if (nId == tComponent.nId)
        {
            entt::registry& tRegistry = *(entt::registry*)sub_000000014066B4D0();
            Storage_14083F630& tPool = reinterpret_cast<Storage_14083F630&>(reinterpret_cast<Registry_14053A5B0&>(tRegistry).Assure());
            tPool.entt::basic_sparse_set<entt::entity>::emplace(nEntity);
            tPool.tConstruction.publish(tRegistry, nEntity);
        }
    }
};

// 0x000000014083F630
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14083F630>::each<Visit_14083F630>(Visit_14083F630) const;
