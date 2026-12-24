// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140840270
{
    int a00[0x34];
};
struct Second_140840270
{
    int a00[0x36];
};
struct Third_140840270 {};
struct Without0_140840270 {};

void sub_000000014080BE30(entt::entity nEntity, First_140840270& tFirst, Second_140840270& tSecond);   // 0x000000014080BE30
struct Visit_140840270
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_140840270& tFirst, Second_140840270& tSecond) const { sub_000000014080BE30(nEntity, tFirst, tSecond); }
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

using View_140840270 = entt::basic_view<entt::entity, entt::exclude_t<Without0_140840270>, First_140840270, Second_140840270, Third_140840270>;

// Calls the visitor for every entity that has all the components.
// 0x0000000140840270
void sub_0000000140840270(const View_140840270* pView, Visit_140840270 tVisit)
{
    pView->each(tVisit);
}
