// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <array>

namespace
{
struct Object_140801220;
struct First_140801220
{
    Object_140801220* pObject;              // 0x00
};
struct Second_140801220
{
    int a00[5];
};
}
using View_140801220 = entt::basic_view<entt::entity, entt::exclude_t<>, Second_140801220, First_140801220>;

// non-original: the library's own bodies, given again only to name the function that stands out of line here
// and to have end() inlined, as the original has it.
template<> View_140801220::iterator View_140801220::begin() const;   // 0x0000000140844780
template<> __forceinline View_140801220::iterator View_140801220::end() const
{
    const auto unchecked = [&]()
    {
        std::size_t pos{};
        unchecked_type other{};
        static_cast<void>(std::get<0>(pools) == view ? nullptr : (other[pos] = std::get<0>(pools), other[pos++]));
        static_cast<void>(std::get<1>(pools) == view ? nullptr : (other[pos] = std::get<1>(pools), other[pos++]));
        return other;
    };
    return *this ? iterator{view->begin(), view->end(), view->end(), unchecked(), filter} : iterator{};
}

struct Registry_14083F2A0;
struct Owner_14083F2A0
{
    Registry_14083F2A0* pRegistry;          // 0x00
    View_140801220 sub_000000014083F2A0() const;   // 0x000000014083F2A0
};
struct World_140801220
{
    char pad00[0x68];
    Owner_14083F2A0 tOwner;                 // 0x68
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

// The parameter that the function has a home for; no caller sets it and nothing reads its value.
struct Unused_140801220
{
    std::array<void*, 1> a00;
};

static __forceinline void SetFirst_140801220(const View_140801220& tView, const View_140801220::iterator& tBegin, Object_140801220*& pResult)
{
    const View_140801220 tSame = tView;
    if (tBegin != tSame.end())
        pResult = tSame.get<First_140801220>(*tView.begin()).pObject;
}

// The first object of the world that has both components, or null.
// 0x0000000140801220
Object_140801220* sub_0000000140801220(Unused_140801220 tUnused)
{
    const Unused_140801220 tCopy = tUnused;
    (void)tCopy;
    Object_140801220* pResult = nullptr;
    const View_140801220 tView = static_cast<World_140801220*>(sub_000000014066B4D0())->tOwner.sub_000000014083F2A0();
    SetFirst_140801220(tView, tView.begin(), pResult);
    return pResult;
}
