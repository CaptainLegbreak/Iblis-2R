// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140527BC0
{
    int a00[0x18];
};
struct Second_140527BC0
{
    int a00[0x4];
};
struct Without0_140527BC0 {};

struct Visit_140527BC0
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140527BC0& tFirst, Second_140527BC0& tSecond) const;   // 0x0000000140503920
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140527BC0
template void entt::basic_view<entt::entity, entt::exclude_t<Without0_140527BC0>, First_140527BC0, Second_140527BC0>::each(Visit_140527BC0) const;
