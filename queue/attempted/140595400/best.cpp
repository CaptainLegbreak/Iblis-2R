// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140595400
{
    int a00[0x34];
};
struct Second_140595400
{
    int a00[0xc];
};

struct Visit_140595400
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08

    void operator()(const entt::entity nEntity, First_140595400& tFirst, Second_140595400& tSecond) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001405AF4C0(Visit_140595400& tVisit, std::tuple<entt::entity, First_140595400&, Second_140595400&>&& tPack);   // 0x00000001405AF4C0
namespace std
{
inline void apply(Visit_140595400& tVisit, std::tuple<entt::entity, First_140595400&, Second_140595400&>&& tPack)
{
    sub_00000001405AF4C0(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140595400
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140595400, Second_140595400>::each(Visit_140595400) const;
