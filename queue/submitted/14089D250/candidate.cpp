// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <emmintrin.h>

struct Vec3_140867150
{
    float a[3];
};
struct Camera_14058B180
{
    Vec3_140867150 GroundPoint() const;     // 0x0000000140867150
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40

struct Focus_140175610
{
    int a00[4];
};
struct Transform_140175400
{
    char a00[0x70];
    __m128 vPosition;                       // 0x70
    char a80[0x50];
};
using View_14089D250 = entt::basic_view<entt::entity, entt::exclude_t<>, Focus_140175610, Transform_140175400>;
template<> template<> entt::storage_traits<entt::entity, Focus_140175610>::storage_type* entt::registry::assure<Focus_140175610>();   // 0x0000000140175610
template<> template<> entt::storage_traits<entt::entity, Transform_140175400>::storage_type* entt::registry::assure<Transform_140175400>();   // 0x0000000140175400

// non-original: the library's own bodies, given again only to name the function that stands out of line here
// and to have end() inlined, as the original has it.
template<> View_14089D250::iterator View_14089D250::begin() const;   // 0x0000000140844780
template<> __forceinline View_14089D250::iterator View_14089D250::end() const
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

// A place in the world and the entity that gave it.
struct Place_14089D250
{
    explicit Place_14089D250(entt::registry& tRegistry);

    float a00[4];                           // 0x00
    entt::entity nEntity;                   // 0x10
};

static __forceinline __m128 Load(const Vec3_140867150& v)
{
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(v.a))), _mm_load_ss(&v.a[2]));
}

// The place of the entity in focus, or the point on the ground that the camera looks at.
// 0x000000014089D250
Place_14089D250::Place_14089D250(entt::registry& tRegistry)
{
    const View_14089D250 tView = tRegistry.view<Focus_140175610, Transform_140175400>();
    const View_14089D250 tCopy = tView;
    if (tView.begin() != tCopy.end())
    {
        const entt::entity nFound = *tView.begin();
        _mm_storeu_ps(a00, tCopy.get<Transform_140175400>(nFound).vPosition);
        nEntity = nFound;
    }
    else
    {
        sub_00000001407EA880();
        _mm_storeu_ps(a00, Load(sub_0000000140801D40()->GroundPoint()));
        nEntity = entt::null;
    }
}
