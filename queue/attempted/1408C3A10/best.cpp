// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: lets the smaller pool drive the visit of the entities
// that have both components and calls 0x1408DF6F0 on the object of each one.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct Object_1408DF6F0;
void sub_00000001408DF6F0(Object_1408DF6F0* pObject);   // 0x00000001408DF6F0

struct C0_1408C3A10
{
    Object_1408DF6F0* pObject;                  // 0x00
    char unk0x08[0x28];
};
struct C1_1408C3A10 {};

struct Visit_1408C3A10
{
    void* pUnused;                              // 0x00

    void operator()(C0_1408C3A10& t0) const
    {
        sub_00000001408DF6F0(t0.pObject);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001408C3A10
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_1408C3A10, C1_1408C3A10>::each(Visit_1408C3A10) const;
