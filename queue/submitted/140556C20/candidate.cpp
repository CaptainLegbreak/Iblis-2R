// iblis: std:c++17
// EnTT 3.6 (MIT): gives an entity its component of three empty boxes.
#include <intrin.h>
#include <cstdint>
#include <cfloat>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct alignas(16) Vec4_140556C20
{
    float x, y, z, w;
};
// The corners of a box that nothing is in yet.
static constexpr Vec4_140556C20 kEmptyMin = { FLT_MAX, FLT_MAX, FLT_MAX, 1.0f };
static constexpr Vec4_140556C20 kEmptyMax = { -FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f };
struct Box_140556C20
{
    Vec4_140556C20 vMin = kEmptyMin;        // 0x00
    Vec4_140556C20 vMax = kEmptyMax;        // 0x10
};
struct Component_140839390
{
    Box_140556C20 tFirst;                   // 0x00
    Box_140556C20 tSecond;                  // 0x20
    Box_140556C20 tThird;                   // 0x40
};
template<> template<> __declspec(noalias) Component_140839390* std::vector<Component_140839390>::_Emplace_reallocate<Component_140839390>(Component_140839390* const pWhere, Component_140839390&& tValue);   // 0x00000001405B6BE0
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_140556C20 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_140839390> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Component_140839390& Emplace(entt::registry& tRegistry, const entt::entity nEntity);
};

// 0x0000000140556C20
Component_140839390& Storage_140556C20::Emplace(entt::registry& tRegistry, const entt::entity nEntity)
{
    tInstances.push_back(Component_140839390{});
    entt::basic_sparse_set<entt::entity>::emplace(nEntity);
    tConstruction.publish(tRegistry, nEntity);
    return tInstances[index(nEntity)];
}
