// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140595100
{
    int a00[0x34];
};
struct Second_140595100
{
    int a00[0x2];
};
struct Third_140595100 {};

struct Visit_140595100
{
    void* p00;                                 // 0x00

    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void operator()(const entt::entity nEntity, First_140595100& tFirst, Second_140595100& tSecond) const;   // 0x00000001405AF250
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140595100
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140595100, Second_140595100, Third_140595100>::each(Visit_140595100) const;
