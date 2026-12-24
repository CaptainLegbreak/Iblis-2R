// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140900830
{
    int a00[0xa4];
};
struct Second_140900830
{
    int a00[0x4];
};
struct Third_140900830 {};

struct Visit_140900830
{
    void* p00;                                 // 0x00

    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void operator()(const entt::entity nEntity, First_140900830& tFirst, Second_140900830& tSecond) const;   // 0x00000001408FFF00
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140900830
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140900830, Second_140900830, Third_140900830>::each(Visit_140900830) const;
