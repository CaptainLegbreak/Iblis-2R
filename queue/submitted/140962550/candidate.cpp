// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140962550
{
    int a00[0x34];
};
struct Second_140962550
{
    int a00[0x15];
};
struct Third_140962550 {};

struct Owner_140962550;
void sub_0000000140960060(Owner_140962550* pOwner, const First_140962550& tFirst, const Second_140962550& tSecond);   // 0x0000000140960060

struct Visit_140962550
{
    Owner_140962550* pOwner;                   // 0x00

    void operator()(entt::entity, const First_140962550& tFirst, const Second_140962550& tSecond) const
    {
        sub_0000000140960060(pOwner, tFirst, tSecond);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has all the components.
// 0x0000000140962550
template void entt::basic_view<entt::entity, entt::exclude_t<>, const First_140962550, const Second_140962550, const Third_140962550>::each(Visit_140962550) const;
