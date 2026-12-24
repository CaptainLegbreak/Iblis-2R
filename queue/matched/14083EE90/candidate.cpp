// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14083EE90
{
    int a00[0x22];
};
struct Second_14083EE90
{
    int a00[0xc];
};

void sub_0000000140894C60(void* p00, entt::entity nEntity, First_14083EE90& tFirst, Second_14083EE90& tSecond);   // 0x0000000140894C60
// iblis: differs EnTT hands over the entity and its components; the definition has names of its own for them
struct Visit_14083EE90
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_14083EE90& tFirst, Second_14083EE90& tSecond) const { sub_0000000140894C60(p00, nEntity, tFirst, tSecond); }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x000000014083EE90
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_14083EE90, Second_14083EE90>::each(Visit_14083EE90) const;
