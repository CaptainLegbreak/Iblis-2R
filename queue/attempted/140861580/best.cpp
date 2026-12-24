// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140861580
{
    int a00[0x36];
};
struct Second_140861580
{
    int a00[0x34];
};

struct Visit_140861580
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
    void* p10;                                 // 0x10

    void operator()(const First_140861580& tFirst, const Second_140861580& tSecond) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond);
    }
    // noalias (non-original): link-time code generation knew that it keeps no pointer to the visitor.
    __declspec(noalias) void Visit(int nUnused, const First_140861580& tFirst, const Second_140861580& tSecond) const;   // 0x0000000140861A90
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140861580
template void entt::basic_view<entt::entity, entt::exclude_t<>, const First_140861580, const Second_140861580>::each(Visit_140861580) const;
