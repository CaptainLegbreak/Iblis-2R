// iblis: std:c++17
// The light system's step: sets how strong the daylight is, then lets three visitors go over the lit entities.
#include <algorithm>
#include <cstdint>
#include <emmintrin.h>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }
struct Light_1408BCB90 { int a00[0xC]; };
struct Attachment_1408BCB90 { int a00[0x34]; };
struct Other_1408BCB90 { int a00[4]; };
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

template <class T> using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
using Set = entt::basic_sparse_set<entt::entity>;

// A view's own layout, with the leading pool picked by the caller.
template <class A, class B> struct ViewParts
{
    std::tuple<Storage<A>*, Storage<B>*> tPools;   // 0x00
    std::tuple<> tFilter;                          // 0x10
    const Set* pSmallest;                          // 0x18

    ViewParts(Storage<A>& a, Storage<B>& b) : tPools(&a, &b) {}
};
struct View_1408C3A10;
void sub_00000001408C3A10(const View_1408C3A10* pView);   // 0x00000001408C3A10
// iblis: differs the callee never reads the visitor it is given
struct Lights_1408C3B80 { Storage<Light_1408BCB90>* pPool; };
struct Visit_1408C3B80
{
    void* pRegistry;                        // 0x00
    float fTime;                            // 0x08
};
void sub_00000001408C3B80(const Lights_1408C3B80* pView, Visit_1408C3B80 tVisit);   // 0x00000001408C3B80
struct View_1408C3DF0;
void sub_00000001408C3DF0(const View_1408C3DF0* pView, void* pRegistry);   // 0x00000001408C3DF0
// iblis: differs the visitor is one pointer, handed over by value

// One registry: each pool getter keeps the class it was verified under.
struct Registry_1404DA110
{
    Storage<Light_1408BCB90>& Assure();   // 0x00000001404DA110
};
struct Registry_140175400
{
    Storage<Attachment_1408BCB90>& Assure();   // 0x0000000140175400
};
struct Registry_140526160
{
    Storage<Other_1408BCB90>& Assure();   // 0x0000000140526160
};
struct D2Object140E76710Strc;
void sub_0000000140E76710(D2Object140E76710Strc* pObject, float fValue);   // 0x0000000140E76710
void* sub_000000014066B4D0();   // 0x000000014066B4D0
float sub_00000001408B9E20();   // 0x00000001408B9E20
extern float g_0000000141C1DA58;   // 0x0000000141C1DA58

struct System_1408BCB90
{
    void* pUnk00;                           // 0x00
    D2Object140E76710Strc* pSky;            // 0x08
};
inline float Root(float f) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(f))); }
template <class T> inline const T& Clamp(const T& t, const T& tLow, const T& tHigh) { return t < tLow ? tLow : tHigh < t ? tHigh : t; }
inline float Saturate(float f) { return Clamp(f, 0.0f, 1.0f); }
inline Registry_1404DA110* Lights(void* p) { return static_cast<Registry_1404DA110*>(p); }

// 0x00000001408BCB90
void sub_00000001408BCB90(System_1408BCB90* pSystem, float fTime)
{
    void* const pRegistry = sub_000000014066B4D0();
    const float fLight = sub_00000001408B9E20();
    const float fDay = 1.0f - Saturate(Root(g_0000000141C1DA58) * 2.0f - 1.0f);
    sub_0000000140E76710(pSystem->pSky, fLight > fDay ? fLight : fDay);
    {
        auto& tA = Lights(pRegistry)->Assure();
        auto& tB = static_cast<Registry_140175400*>(pRegistry)->Assure();
        ViewParts<Light_1408BCB90, Attachment_1408BCB90> tView(tA, tB);
        tView.pSmallest = (std::max)({ (const Set*)&tA, (const Set*)&tB }, [](const auto* a, const auto* b) { const auto n = b->size(); const auto m = a->size(); return n < m; });
        sub_00000001408C3A10(reinterpret_cast<const View_1408C3A10*>(&tView));
    }
    {
        const Lights_1408C3B80 tView = { &Lights(pRegistry)->Assure() };
        sub_00000001408C3B80(&tView, Visit_1408C3B80{ pRegistry, fTime });
    }
    {
        auto& tA = Lights(pRegistry)->Assure();
        auto& tB = static_cast<Registry_140526160*>(pRegistry)->Assure();
        ViewParts<Light_1408BCB90, Other_1408BCB90> tView(tA, tB);
        tView.pSmallest = (std::min)({ (const Set*)&tA, (const Set*)&tB }, [](const auto* a, const auto* b) { return a->size() < b->size(); });
        sub_00000001408C3DF0(reinterpret_cast<const View_1408C3DF0*>(&tView), pRegistry);
    }
}
