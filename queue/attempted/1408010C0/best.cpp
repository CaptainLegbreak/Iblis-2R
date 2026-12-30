// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Object_1408010C0;
namespace
{
struct First_1408010C0
{
    Object_1408010C0* pObject;              // 0x00
};
struct Second_1408010C0
{
    int a00[5];
};
}
using View_1408010C0 = entt::basic_view<entt::entity, entt::exclude_t<>, Second_1408010C0, First_1408010C0>;

// The iterator of a view without a smallest pool: the library's default constructor.
// 0x00000001404C5410
__declspec(noinline) static View_1408010C0::iterator sub_00000001404C5410() { return View_1408010C0::iterator{}; }
// non-original: the library's own bodies, given again only to name the functions that stand out of line here
// 0x00000001404C4410
template<> __declspec(noinline) View_1408010C0::iterator View_1408010C0::begin() const
{
    return *this ? iterator{view->begin(), view->end(), view->begin(), unchecked(view), filter} : sub_00000001404C5410();
}
template<> __forceinline View_1408010C0::iterator View_1408010C0::end() const
{
    return *this ? iterator{view->begin(), view->end(), view->end(), unchecked(view), filter} : sub_00000001404C5410();
}

struct Tag_1408010C0 {}; struct Tag8_1408010C0 { void* p; };
struct Registry_14083F170;
struct Owner_14083F170
{
    Registry_14083F170* pRegistry;          // 0x00
    View_1408010C0 sub_000000014083F170() const;   // 0x000000014083F170
};
struct World_1408010C0
{
    char pad00[0x68];
    Owner_14083F170 tOwner;                 // 0x68
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

// The first object of the world that has both components, or null.
// 0x00000001408010C0
Object_1408010C0* sub_00000001408010C0( )
{
    const View_1408010C0 tView = static_cast<World_1408010C0*>(sub_000000014066B4D0())->tOwner.sub_000000014083F170();
    return tView.begin() != tView.end() ? tView.get<First_1408010C0>(*tView.begin()).pObject : nullptr;
}
