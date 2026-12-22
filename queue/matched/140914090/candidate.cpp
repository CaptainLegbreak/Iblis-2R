// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: lets the smaller pool drive the visit of the entities
// that have both components; each visited component's mark is cleared and the entity it names is destroyed.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct C0_140914090
{
    char unk0x00[0x2C];
    int nMark;                                  // 0x2C
    char unk0x30[0x10];
    unsigned int nTarget;                       // 0x40
    char unk0x44[0x10];
};
struct C1_140914090 {};
struct Registry_140828A30;
void sub_000000014057FBF0(Registry_140828A30* pRegistry, unsigned int nEntity);   // 0x000000014057FBF0

struct Visit_140914090
{
    Registry_140828A30* pRegistry;              // 0x00

    void operator()(C0_140914090& t0) const
    {
        const unsigned int nTarget = t0.nTarget;
        t0.nMark = 0;
        sub_000000014057FBF0(pRegistry, nTarget);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140914090
template void entt::basic_view<entt::entity, entt::exclude_t<>, C0_140914090, C1_140914090>::each(Visit_140914090) const;
