// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14059BA10
{
    int a00[0x9];
};
struct Second_14059BA10
{
    int a00[0x34];
};
struct Third_14059BA10
{
    int a00[0x18];
};

void sub_0000000140597D90(entt::entity nEntity, First_14059BA10& tFirst, Second_14059BA10& tSecond, Third_14059BA10& tThird);   // 0x0000000140597D90
struct Visit_14059BA10
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_14059BA10& tFirst, Second_14059BA10& tSecond, Third_14059BA10& tThird) const { sub_0000000140597D90(nEntity, tFirst, tSecond, tThird); }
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

using View_14059BA10 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14059BA10, Second_14059BA10, Third_14059BA10>;

// Calls the visitor for every entity that has all the components.
// 0x000000014059BA10
void sub_000000014059BA10(const View_14059BA10* pView, Visit_14059BA10 tVisit)
{
    pView->each(tVisit);
}
