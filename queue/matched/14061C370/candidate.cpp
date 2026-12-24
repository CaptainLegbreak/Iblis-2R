// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct Object_140644A30;
void sub_0000000140644A30(Object_140644A30* pObject);   // 0x0000000140644A30
struct First_14061C370
{
    int a00[0x2E];
    Object_140644A30* pObject;                 // 0xB8
    int aC0[4];
};
struct Second_14061C370 {};
struct ExcludeA_14061C370 {};
struct ExcludeB_14061C370 {};

struct Owner_14061C370;
void sub_0000000140616890(Owner_14061C370* pOwner, First_14061C370& tFirst, float fTime);   // 0x0000000140616890

struct Visit_14061C370
{
    Owner_14061C370* pOwner;                   // 0x00
    float fTime;                               // 0x08

    void operator()(const entt::entity, First_14061C370& tFirst) const
    {
        if (tFirst.pObject)
            sub_0000000140644A30(tFirst.pObject);
        sub_0000000140616890(pOwner, tFirst, fTime);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x000000014061C370
template void entt::basic_view<entt::entity, entt::exclude_t<ExcludeA_14061C370, ExcludeB_14061C370>, First_14061C370, Second_14061C370>::each(Visit_14061C370) const;
