// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: lets the smaller pool drive the visit of the entities
// that have both components and calls 0x140951160 on the object of each one.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct Object_140951160;
void sub_0000000140951160(Object_140951160* pObject);   // 0x0000000140951160

struct C0_140935280
{
    Object_140951160* pObject;                  // 0x00
    char unk0x08[0x28];
};
struct C1_140935280 {};

struct Visit_140935280
{
    void* pUnused;                              // 0x00

    void operator()(C0_140935280& t0) const
    {
        sub_0000000140951160(t0.pObject);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140935280
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140935280, C1_140935280>::each(Visit_140935280) const;
