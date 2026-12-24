// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_14059BD50
{
    int a00[0x1];
};
struct Second_14059BD50
{
    int a00[0x4];
};

void sub_0000000140598090(entt::entity nEntity, First_14059BD50& tFirst, Second_14059BD50& tSecond);   // 0x0000000140598090
struct Visit_14059BD50
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_14059BD50& tFirst, Second_14059BD50& tSecond) const { sub_0000000140598090(nEntity, tFirst, tSecond); }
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

using View_14059BD50 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14059BD50, Second_14059BD50>;

// Calls the visitor for every entity that has all the components.
// 0x000000014059BD50
void sub_000000014059BD50(const View_14059BD50* pView, Visit_14059BD50 tVisit)
{
    pView->each(tVisit);
}
