// iblis: std:c++17
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14061C640
{
    int a00[14];
};
struct Second_14061C640 {};
struct ExcludeA_14061C640 {};
struct ExcludeB_14061C640 {};

struct Owner_14061C640;
void sub_0000000140616450(Owner_14061C640* pOwner, First_14061C640& tFirst, float fTime);   // 0x0000000140616450

struct Visit_14061C640
{
    Owner_14061C640* pOwner;                   // 0x00
    float fTime;                               // 0x08

    void operator()(const entt::entity, First_14061C640& tFirst) const { sub_0000000140616450(pOwner, tFirst, fTime); }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x000000014061C640
template void entt::basic_view<entt::entity, entt::exclude_t<ExcludeA_14061C640, ExcludeB_14061C640>, First_14061C640, Second_14061C640>::each(Visit_14061C640) const;
