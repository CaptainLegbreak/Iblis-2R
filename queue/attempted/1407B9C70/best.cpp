// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its component of three empty boxes.
#include <intrin.h>
#include <cstdint>
#include <cfloat>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct alignas(16) Vec4_1404E8380
{
    float x, y, z, w;
};
// The corners of a box that nothing is in yet.
static constexpr Vec4_1404E8380 kEmptyMin = { FLT_MAX, FLT_MAX, FLT_MAX, 1.0f };
static constexpr Vec4_1404E8380 kEmptyMax = { -FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f };
struct Box_1404E8380
{
    Vec4_1404E8380 vMin = kEmptyMin;        // 0x00
    Vec4_1404E8380 vMax = kEmptyMax;        // 0x10
};
struct Component_1407C81D0
{
    Box_1404E8380 tFirst;                   // 0x00
    Box_1404E8380 tSecond;                  // 0x20
    Box_1404E8380 tThird;                   // 0x40
};
// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new, removed and changed ones.
struct Storage_1404E8380 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1407C81D0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50
    entt::sigh<void(entt::registry&, const entt::entity)> tDestruction;    // 0x68
    entt::sigh<void(entt::registry&, const entt::entity)> tUpdate;         // 0x80

    Component_1407C81D0& Emplace(entt::registry& tRegistry, const entt::entity nEntity);   // 0x00000001404E8380
    Component_1407C81D0& Get(const entt::entity nEntity) 
    {
        return tInstances[index(nEntity)];
    }
    template <class F> decltype(auto) Patch(entt::registry& tRegistry, const entt::entity nEntity, F&& fn)
    {
        fn(Get(nEntity));
        tUpdate.publish(tRegistry, nEntity);
        return Get(nEntity);
    }
};
struct Registry_140173C70
{
    Storage_1404E8380& sub_000000014051F3D0();   // 0x000000014051F3D0
};

// Empties the entity's three boxes and tells who listens, or gives it the component when it has none.
// 0x00000001407B9C70
Component_1407C81D0& sub_00000001407B9C70(Registry_140173C70* pRegistry, const entt::entity nEntity)
{
    Storage_1404E8380& tStorage = pRegistry->sub_000000014051F3D0();
    entt::registry& tRegistry = reinterpret_cast<entt::registry&>(*pRegistry);
    return tStorage.contains(nEntity)
        ? tStorage.Patch(tRegistry, nEntity, [](Component_1407C81D0& t)
        {
            t = Component_1407C81D0{};
        })
        : tStorage.Emplace(tRegistry, nEntity);
}
