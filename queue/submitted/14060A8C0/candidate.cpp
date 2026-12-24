// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14060A8C0
{
    int a00[0x9];
};
struct Second_14060A8C0
{
    int a00[0x34];
};
struct Third_14060A8C0
{
    int a00[0x18];
};

void sub_0000000140606C80(entt::entity nEntity, First_14060A8C0& tFirst, Second_14060A8C0& tSecond, Third_14060A8C0& tThird);   // 0x0000000140606C80
struct Visit_14060A8C0
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_14060A8C0& tFirst, Second_14060A8C0& tSecond, Third_14060A8C0& tThird) const { sub_0000000140606C80(nEntity, tFirst, tSecond, tThird); }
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

using View_14060A8C0 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14060A8C0, Second_14060A8C0, Third_14060A8C0>;

// Calls the visitor for every entity that has all the components.
// 0x000000014060A8C0
void sub_000000014060A8C0(const View_14060A8C0* pView, Visit_14060A8C0 tVisit)
{
    pView->each(tVisit);
}
