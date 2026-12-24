// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }
struct First_1408C3A10
{
    void* p00;                                 // 0x00
    int a08[0xA];
};
struct Second_1408C3A10 {};

void sub_00000001408DF6F0(void* pObject);   // 0x00000001408DF6F0
struct Visit_1408C3A10
{
    void* p00;                                 // 0x00

    void operator()(First_1408C3A10& tFirst) const { sub_00000001408DF6F0(tFirst.p00); }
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

using View_1408C3A10 = entt::basic_view<entt::entity, entt::exclude_t<>, First_1408C3A10, Second_1408C3A10>;

// Calls the visitor for every entity that has all the components.
// 0x00000001408C3A10
void sub_00000001408C3A10(const View_1408C3A10* pView, Visit_1408C3A10 tVisit)
{
    pView->each(tVisit);
}
