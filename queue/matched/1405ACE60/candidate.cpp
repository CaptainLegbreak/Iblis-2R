// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1405ACE60
{
    int a00[14];
};
struct Second_1405ACE60 {};
struct ExcludeA_1405ACE60 {};
struct ExcludeB_1405ACE60 {};

struct Owner_1405ACE60;
void sub_00000001405A7460(Owner_1405ACE60* pOwner, First_1405ACE60& tFirst, float fTime);   // 0x00000001405A7460

struct Visit_1405ACE60
{
    Owner_1405ACE60* pOwner;                   // 0x00
    float fTime;                               // 0x08

    void operator()(const entt::entity, First_1405ACE60& tFirst) const { sub_00000001405A7460(pOwner, tFirst, fTime); }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001405ACE60
template void entt::basic_view<entt::entity, entt::exclude_t<ExcludeA_1405ACE60, ExcludeB_1405ACE60>, First_1405ACE60, Second_1405ACE60>::each(Visit_1405ACE60) const;
