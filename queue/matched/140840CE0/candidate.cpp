// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140840CE0
{
    int a00[0x34];
};
struct Second_140840CE0
{
    int a00[0x16];
};
struct Third_140840CE0 {};

void sub_000000014080C6A0(entt::entity nEntity, First_140840CE0& tFirst, Second_140840CE0& tSecond);   // 0x000000014080C6A0
struct Visit_140840CE0
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_140840CE0& tFirst, Second_140840CE0& tSecond) const { sub_000000014080C6A0(nEntity, tFirst, tSecond); }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entity/storage.hpp"
// non-original: link-time code generation put the loop into its only caller.
#define each(...) __forceinline each(__VA_ARGS__)
#define traverse(...) __forceinline traverse(__VA_ARGS__)
#include "entt/entity/view.hpp"
#undef each
#undef traverse
#include "entt/entt.hpp"

using View_140840CE0 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140840CE0, Second_140840CE0, Third_140840CE0>;

// Calls the visitor for every entity that has all the components.
// 0x0000000140840CE0
void sub_0000000140840CE0(const View_140840CE0* pView, Visit_140840CE0 tVisit)
{
    pView->each(tVisit);
}
