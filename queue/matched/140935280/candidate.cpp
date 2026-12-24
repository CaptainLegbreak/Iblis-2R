// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_140935280
{
    void* p00;                                 // 0x00
    int a08[0xA];
};
struct Second_140935280 {};

void sub_0000000140951160(void* pObject);   // 0x0000000140951160
struct Visit_140935280
{
    void* p00;                                 // 0x00

    void operator()(First_140935280& tFirst) const { sub_0000000140951160(tFirst.p00); }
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

using View_140935280 = entt::basic_view<entt::entity, entt::exclude_t<>, First_140935280, Second_140935280>;

// Calls the visitor for every entity that has all the components.
// 0x0000000140935280
void sub_0000000140935280(const View_140935280* pView, Visit_140935280 tVisit)
{
    pView->each(tVisit);
}
