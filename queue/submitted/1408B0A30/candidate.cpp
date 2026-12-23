// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: marks every entity whose id is the one asked for.
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1408B0A30
{
    unsigned long long nId;                 // 0x00
};
struct Tag_1408B0A30 {};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

void* sub_00000001406DB100();   // 0x00000001406DB100
struct Pool_1405A8EE0;
struct Registry_1405A8EE0
{
    Pool_1405A8EE0& Assure();   // 0x00000001405A8EE0
};
// The mark's pool: the sparse set, then who is told about new ones.
struct Storage_1408B0A30 : entt::basic_sparse_set<entt::entity>
{
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x38
};

struct Visit_1408B0A30
{
    const unsigned long long& nId;          // 0x00

    void operator()(entt::entity nEntity, const Component_1408B0A30& tComponent) const
    {
        if (nId == tComponent.nId)
        {
            entt::registry& tRegistry = *(entt::registry*)sub_00000001406DB100();
            Storage_1408B0A30& tPool = reinterpret_cast<Storage_1408B0A30&>(reinterpret_cast<Registry_1405A8EE0&>(tRegistry).Assure());
            tPool.entt::basic_sparse_set<entt::entity>::emplace(nEntity);
            tPool.tConstruction.publish(tRegistry, nEntity);
        }
    }
};

// 0x00000001408B0A30
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1408B0A30>::each<Visit_1408B0A30>(Visit_1408B0A30) const;
