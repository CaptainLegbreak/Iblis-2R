// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408411C0
{
    int a00[0x34];
};
struct Second_1408411C0 {};
struct Third_1408411C0 {};

void sub_000000014080D660(entt::entity nEntity, First_1408411C0& tFirst);   // 0x000000014080D660
struct Visit_1408411C0
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_1408411C0& tFirst) const { sub_000000014080D660(nEntity, tFirst); }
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

using View_1408411C0 = entt::basic_view<entt::entity, entt::exclude_t<>, First_1408411C0, Second_1408411C0, Third_1408411C0>;

// Calls the visitor for every entity that has all the components.
// 0x00000001408411C0
void sub_00000001408411C0(const View_1408411C0* pView, Visit_1408411C0 tVisit)
{
    pView->each(tVisit);
}
