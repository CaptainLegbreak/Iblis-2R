// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct Object_1405D50C0;
void sub_00000001405D50C0(Object_1405D50C0* pObject);   // 0x00000001405D50C0
struct First_1405ACB90
{
    int a00[0x2E];
    Object_1405D50C0* pObject;                 // 0xB8
    int aC0[4];
};
struct Second_1405ACB90 {};
struct ExcludeA_1405ACB90 {};
struct ExcludeB_1405ACB90 {};

struct Owner_1405ACB90;
void sub_00000001405A78A0(Owner_1405ACB90* pOwner, First_1405ACB90& tFirst, float fTime);   // 0x00000001405A78A0

struct Visit_1405ACB90
{
    Owner_1405ACB90* pOwner;                   // 0x00
    float fTime;                               // 0x08

    void operator()(const entt::entity, First_1405ACB90& tFirst) const
    {
        if (tFirst.pObject)
            sub_00000001405D50C0(tFirst.pObject);
        sub_00000001405A78A0(pOwner, tFirst, fTime);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001405ACB90
template void entt::basic_view<entt::entity, entt::exclude_t<ExcludeA_1405ACB90, ExcludeB_1405ACB90>, First_1405ACB90, Second_1405ACB90>::each(Visit_1405ACB90) const;
