// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component...>::each: the smaller pool drives the visit of the entities
// that have both components and passes them on as one pack. The visit has no captures.
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct First_1405366A0 { int aData[52]; };
struct Second_1405366A0 { int aData[12]; };
struct Pack_1405366A0;

struct Visit_1405366A0;
void sub_000000014053BE20(const Visit_1405366A0* pUnused, const Pack_1405366A0* pPack);   // 0x000000014053BE20

struct Visit_1405366A0
{
    void operator()(entt::entity nEntity, First_1405366A0& tFirst, Second_1405366A0& tSecond) const;
};

namespace std
{
inline void apply(Visit_1405366A0& tVisit, std::tuple<entt::entity, First_1405366A0&, Second_1405366A0&>&& tPack)
{
    // The visit has no captures; the original passes no pointer to it.
    sub_000000014053BE20(nullptr, reinterpret_cast<const Pack_1405366A0*>(&tPack));
}
}

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001405366A0
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_1405366A0, Second_1405366A0>::each(Visit_1405366A0) const;
