// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <array>

struct Camera_14058B180;
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40

namespace
{
struct First_1407DB3C0
{
    Camera_14058B180* pObject;              // 0x00
};
struct Second_1407DB3C0
{
    int a00[5];
};
}
using View_1407DB3C0 = entt::basic_view<entt::entity, entt::exclude_t<>, Second_1407DB3C0, First_1407DB3C0>;

// The iterator of a view without a smallest pool: the library's default constructor.
View_1407DB3C0::iterator sub_00000001404C5410();   // 0x00000001404C5410
// iblis: differs the same library function for this view; its component types have names of their own here
// non-original: the library's own bodies, given again only to name the function that stands out of line here
// and to have end() inlined, as the original has it.
template<> View_1407DB3C0::iterator View_1407DB3C0::begin() const;   // 0x00000001404C4410
template<> __forceinline View_1407DB3C0::iterator View_1407DB3C0::end() const
{
    const auto unchecked = [&]()
    {
        std::size_t pos{};
        unchecked_type other{};
        static_cast<void>(std::get<0>(pools) == view ? nullptr : (other[pos] = std::get<0>(pools), other[pos++]));
        static_cast<void>(std::get<1>(pools) == view ? nullptr : (other[pos] = std::get<1>(pools), other[pos++]));
        return other;
    };
    return *this ? iterator{view->begin(), view->end(), view->end(), unchecked(), filter} : sub_00000001404C5410();
}

struct Registry_14083F040;
struct Owner_14083F040
{
    Registry_14083F040* pRegistry;          // 0x00
    View_1407DB3C0 sub_000000014083F040() const;   // 0x000000014083F040
};
struct World_1407DB3C0
{
    char pad00[0x68];
    Owner_14083F040 tOwner;                 // 0x68
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

// The parameter that the function has a home for; no caller sets it and nothing reads its value.
struct Unused_1407DB3C0
{
    std::array<void*, 1> a00;
};

static __forceinline void SetFirst_1407DB3C0(const View_1407DB3C0& tView, const View_1407DB3C0::iterator& tBegin, Camera_14058B180*& pResult)
{
    const View_1407DB3C0 tSame = tView;
    pResult = tBegin != tSame.end() ? tSame.get<First_1407DB3C0>(*tView.begin()).pObject : pResult;
}

// Whether the current camera is the first one of the world that has both components.
// 0x00000001407DB3C0
bool sub_00000001407DB3C0(Unused_1407DB3C0 tUnused)
{
    const Unused_1407DB3C0 tCopy = tUnused;
    (void)tCopy;
    Camera_14058B180* pResult = nullptr;
    const View_1407DB3C0 tView = static_cast<World_1407DB3C0*>(sub_000000014066B4D0())->tOwner.sub_000000014083F040();
    SetFirst_1407DB3C0(tView, tView.begin(), pResult);
    return sub_0000000140801D40() == pResult;
}
