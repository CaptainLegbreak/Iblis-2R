// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1404C7A70
{
    int a00[0x22];
};
struct Second_1404C7A70
{
    int a00[0x34];
};
struct Third_1404C7A70
{
    int a00[0x3];
};

struct Visit_1404C7A70
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void operator()(const entt::entity nEntity, First_1404C7A70& tFirst, Second_1404C7A70& tSecond, Third_1404C7A70& tThird) const;   // 0x00000001404BFE30
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001404C7A70
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1404C7A70, Second_1404C7A70, Third_1404C7A70>::each(Visit_1404C7A70) const;
