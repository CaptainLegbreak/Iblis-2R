// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140935660
{
    int a00[0xc];
};
struct Second_140935660
{
    int a00[0x50];
};

struct Visit_140935660
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_140935660& tFirst, Second_140935660& tSecond) const;   // 0x0000000140941740
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140935660
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140935660, Second_140935660>::each(Visit_140935660) const;
