// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140841490
{
    int a00[0x34];
};
struct Second_140841490
{
    int a00[0x18];
};
struct Third_140841490 {};

void sub_000000014080CC10(entt::entity nEntity, First_140841490& tFirst, Second_140841490& tSecond);   // 0x000000014080CC10
// iblis: differs EnTT hands over the entity and its components; the definition has names and an unused parameter of its own
struct Visit_140841490
{
    void* p00;                                 // 0x00

    void operator()(const entt::entity nEntity, First_140841490& tFirst, Second_140841490& tSecond) const { sub_000000014080CC10(nEntity, tFirst, tSecond); }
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

using View_140841490 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140841490, Second_140841490, Third_140841490>;

// Calls the visitor for every entity that has all the components.
// 0x0000000140841490
void sub_0000000140841490(const View_140841490* pView, Visit_140841490 tVisit)
{
    pView->each(tVisit);
}
