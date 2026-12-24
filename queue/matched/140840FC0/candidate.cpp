// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140840FC0
{
    int a00[0x34];
};
struct Second_140840FC0 {};
struct Without0_140840FC0 {};
struct Result_140840FC0
{
    float f00[16];
};

Result_140840FC0 sub_000000014080CC40(entt::entity nEntity, First_140840FC0& tFirst);   // 0x000000014080CC40
struct Visit_140840FC0
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_140840FC0& tFirst) const { sub_000000014080CC40(nEntity, tFirst); }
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

using View_140840FC0 = entt::basic_view<entt::entity, entt::exclude_t<Without0_140840FC0>, First_140840FC0, Second_140840FC0>;

// Calls the visitor for every entity that has all the components.
// 0x0000000140840FC0
void sub_0000000140840FC0(const View_140840FC0* pView, Visit_140840FC0 tVisit)
{
    pView->each(tVisit);
}
