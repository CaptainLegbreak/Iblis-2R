// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14060AC00
{
    int a00[0x1];
};
struct Second_14060AC00
{
    int a00[0x4];
};

void sub_0000000140606F80(entt::entity nEntity, First_14060AC00& tFirst, Second_14060AC00& tSecond);   // 0x0000000140606F80
struct Visit_14060AC00
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_14060AC00& tFirst, Second_14060AC00& tSecond) const { sub_0000000140606F80(nEntity, tFirst, tSecond); }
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

using View_14060AC00 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14060AC00, Second_14060AC00>;

// Calls the visitor for every entity that has all the components.
// 0x000000014060AC00
void sub_000000014060AC00(const View_14060AC00* pView, Visit_14060AC00 tVisit)
{
    pView->each(tVisit);
}
