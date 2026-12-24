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
template<> template<> __declspec(noalias) Component_1407C81D0* std::vector<Component_1407C81D0>::_Emplace_reallocate<Component_1407C81D0>(Component_1407C81D0* const pWhere, Component_1407C81D0&& tValue);   // 0x0000000140548110
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1404E8380 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1407C81D0> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_1407C81D0& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

// 0x00000001404E8380
Component_1407C81D0& Storage_1404E8380::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    tInstances.push_back(Component_1407C81D0{});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
