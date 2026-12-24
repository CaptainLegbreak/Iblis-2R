// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14088F290
{
    int a00[0xa4];
};
struct Second_14088F290
{
    int a00[0x4];
};
struct Third_14088F290 {};

struct Visit_14088F290
{
    void* p00;                                 // 0x00

    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void operator()(const entt::entity nEntity, First_14088F290& tFirst, Second_14088F290& tSecond) const;   // 0x000000014088E960
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x000000014088F290
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_14088F290, Second_14088F290, Third_14088F290>::each(Visit_14088F290) const;
