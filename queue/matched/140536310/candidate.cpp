// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140536310
{
    int a00[0x22];
};
struct Second_140536310
{
    int a00[0x34];
};
struct Third_140536310
{
    int a00[0x3];
};

struct Visit_140536310
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void operator()(const entt::entity nEntity, First_140536310& tFirst, Second_140536310& tSecond, Third_140536310& tThird) const;   // 0x000000014052E6D0
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140536310
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140536310, Second_140536310, Third_140536310>::each(Visit_140536310) const;
