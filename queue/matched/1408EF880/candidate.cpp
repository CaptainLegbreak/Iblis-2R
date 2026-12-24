// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408EF880
{
    int a00[0x34];
};
struct Second_1408EF880
{
    int a00[0x15];
};
struct Third_1408EF880 {};

struct Owner_1408EF880;
void sub_00000001408ED390(Owner_1408EF880* pOwner, const First_1408EF880& tFirst, const Second_1408EF880& tSecond);   // 0x00000001408ED390

struct Visit_1408EF880
{
    Owner_1408EF880* pOwner;                   // 0x00

    void operator()(entt::entity, const First_1408EF880& tFirst, const Second_1408EF880& tSecond) const
    {
        sub_00000001408ED390(pOwner, tFirst, tSecond);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x00000001408EF880
template void entt::basic_view<entt::entity, entt::exclude_t<>, const First_1408EF880, const Second_1408EF880, const Third_1408EF880>::each(Visit_1408EF880) const;
