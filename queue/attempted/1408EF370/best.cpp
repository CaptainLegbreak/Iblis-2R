// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408EF370
{
    int a00[0x18];
};
struct Second_1408EF370
{
    int a00[0x34];
};
struct Third_1408EF370 {};

struct Visit_1408EF370
{
    void* p00;                                 // 0x00
    void* p08;                                 // 0x08
    void* p10;                                 // 0x10
    void* p18;                                 // 0x18

    void operator()(First_1408EF370& tFirst, Second_1408EF370& tSecond) const;
};

// std::apply for the visitor, which the original keeps out of line.
// noalias (non-original): link-time code generation knew that it keeps no pointer to the pack.
__declspec(noalias) void sub_00000001408F0B60(Visit_1408EF370& tVisit, std::tuple<First_1408EF370&, Second_1408EF370&>&& tPack);   // 0x00000001408F0B60
namespace std
{
inline void apply(Visit_1408EF370& tVisit, std::tuple<First_1408EF370&, Second_1408EF370&>&& tPack)
{
    sub_00000001408F0B60(tVisit, std::move(tPack));
    // non-original: the visitor may still write to the pools, so nothing read from them survives the call.
    _ReadWriteBarrier();
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001408EF370
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1408EF370, Second_1408EF370, Third_1408EF370>::each(Visit_1408EF370) const;
