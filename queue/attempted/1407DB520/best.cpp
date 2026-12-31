// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
#include <array>

struct Camera_14058B180
{
    void sub_0000000140866E00(float fX, float fY);   // 0x0000000140866E00
};
bool sub_00000001407DB3C0();   // 0x00000001407DB3C0

namespace
{
struct First_1407DB520
{
    Camera_14058B180* pObject;              // 0x00
};
struct Second_1407DB520
{
    int a00[5];
};
}
using View_1407DB520 = entt::basic_view<entt::entity, entt::exclude_t<>, Second_1407DB520, First_1407DB520>;

// The iterator of a view without a smallest pool: the library's default constructor.
View_1407DB520::iterator sub_00000001404C5410();   // 0x00000001404C5410
// iblis: differs the same library function for this view; its component types have names of their own here
// non-original: the library's own bodies, given again only to name the function that stands out of line here
// and to have end() inlined, as the original has it.
template<> View_1407DB520::iterator View_1407DB520::begin() const;   // 0x00000001404C4410
template<> __forceinline View_1407DB520::iterator View_1407DB520::end() const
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
    View_1407DB520 sub_000000014083F040() const;   // 0x000000014083F040
};
struct World_1407DB520
{
    char pad00[0x68];
    Owner_14083F040 tOwner;                 // 0x68
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

typedef View_1407DB520::iterator VI;
static __forceinline Camera_14058B180* FirstIn_1407DB520(const View_1407DB520& tView, const VI& tBegin)
{
    const View_1407DB520 tSame = tView;
    return tBegin != tSame.end() ? tSame.get<First_1407DB520>(*tView.begin()).pObject : nullptr;
}
// The first camera of the world that has both components, or null.
static __forceinline Camera_14058B180* FirstCamera_1407DB520()
{
    const View_1407DB520 tView = static_cast<World_1407DB520*>(sub_000000014066B4D0())->tOwner.sub_000000014083F040();
    return FirstIn_1407DB520(tView, tView.begin());
}

struct Vec2_1407DB520
{
    float fX;
    float fY;
};
static __forceinline Vec2_1407DB520 operator-(const Vec2_1407DB520& a, const Vec2_1407DB520& b) { const Vec2_1407DB520 t = { a.fX - b.fX, a.fY - b.fY }; return t; }
struct Settings_1407DB520
{
    char pad0000[0x2DAC];
    float fSpeed;                           // 0x2DAC
    char pad2DB0[8];
    bool bEnabled;                          // 0x2DB8
};
extern const float g_0000000141735860;   // 0x0000000141735860

class Drag_1407DB520
{
public:
    bool sub_00000001407DB520(Vec2_1407DB520 vNow);

    Settings_1407DB520* pSettings;          // 0x000
    char pad008[0x300];
    Vec2_1407DB520 vLast;                   // 0x308
    Vec2_1407DB520 vMoved;                  // 0x310
    char pad318[0x10];
    bool bHeld;                             // 0x328
};

// Turns the camera while it is dragged; says whether the move was taken.
// 0x00000001407DB520
bool Drag_1407DB520::sub_00000001407DB520(Vec2_1407DB520 vNow)
{
    vMoved = vNow - vLast;
    if (sub_00000001407DB3C0() && pSettings->bEnabled && bHeld)
    {
        if (Camera_14058B180* pCamera = FirstCamera_1407DB520())
            pCamera->sub_0000000140866E00(-pSettings->fSpeed * g_0000000141735860 * vMoved.fX, pSettings->fSpeed * g_0000000141735860 * vMoved.fY);
    }
    vLast = vNow;
    return pSettings->bEnabled && sub_00000001407DB3C0();
}
