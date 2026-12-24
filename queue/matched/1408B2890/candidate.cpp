// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408B2890
{
    int a00[0x34];
};
struct Second_1408B2890
{
    int a00[0x18];
};
struct Third_1408B2890 {};

void sub_000000014087DE20(entt::entity nEntity, First_1408B2890& tFirst, Second_1408B2890& tSecond);   // 0x000000014087DE20
// iblis: differs EnTT hands over the entity and its components; the definition has names and an unused parameter of its own
struct Visit_1408B2890
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_1408B2890& tFirst, Second_1408B2890& tSecond) const { sub_000000014087DE20(nEntity, tFirst, tSecond); }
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

using View_1408B2890 = entt::basic_view<entt::entity, entt::exclude_t<>, First_1408B2890, Second_1408B2890, Third_1408B2890>;

// Calls the visitor for every entity that has all the components.
// 0x00000001408B2890
void sub_00000001408B2890(const View_1408B2890* pView, Visit_1408B2890 tVisit)
{
    pView->each(tVisit);
}
