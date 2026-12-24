// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408B0290
{
    int a00[0x22];
};
struct Second_1408B0290
{
    int a00[0xc];
};

void sub_0000000140906270(void* p00, entt::entity nEntity, First_1408B0290& tFirst, Second_1408B0290& tSecond);   // 0x0000000140906270
// iblis: differs EnTT hands over the entity and its components; the definition has names of its own for them
struct Visit_1408B0290
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_1408B0290& tFirst, Second_1408B0290& tSecond) const { sub_0000000140906270(p00, nEntity, tFirst, tSecond); }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001408B0290
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408B0290, Second_1408B0290>::each(Visit_1408B0290) const;
