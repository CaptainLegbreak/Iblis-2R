// iblis: std:c++17
// Every so often, by the game's clock: visits the entities with the first three components, then those with the other two.
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }
struct First_14059BA10
{
    int a00[0x9];
};
struct Second_14059BA10
{
    int a00[0x34];
};
struct Third_14059BA10
{
    int a00[0x18];
};
struct First_14059BD50
{
    int a00[0x1];
};
struct Second_14059BD50
{
    int a00[0x4];
};
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

template <class T> using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
using Set = entt::basic_sparse_set<entt::entity>;
using View_14059BA10 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14059BA10, Second_14059BA10, Third_14059BA10>;
using View_14059BD50 = entt::basic_view<entt::entity, entt::exclude_t<>, First_14059BD50, Second_14059BD50>;

// One registry: each pool getter keeps the class it was verified under.
struct Registry_140524590
{
    Storage<First_14059BA10>& Assure();   // 0x0000000140524590
};
struct Registry_140175400
{
    Storage<Second_14059BA10>& Assure();   // 0x0000000140175400
};
struct Registry_140173C70
{
    Storage<Third_14059BA10>& sub_000000014051F3D0();   // 0x000000014051F3D0
};
struct Registry_14051F7F0
{
    Storage<First_14059BD50>& Assure();   // 0x000000014051F7F0
};
struct Registry_140511600
{
    Storage<Second_14059BD50>& Assure();   // 0x0000000140511600
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
void sub_000000014059BA10(const View_14059BA10* pView);   // 0x000000014059BA10
// iblis: differs the callee never reads the visitor it is given
void sub_000000014059BD50(const View_14059BD50* pView);   // 0x000000014059BD50
// iblis: differs the callee never reads the visitor it is given
extern unsigned long long g_0000000141E0B608;   // 0x0000000141E0B608
extern unsigned long long g_0000000141C81558;   // 0x0000000141C81558

inline unsigned long long Frame() { return (unsigned long long)((long long)g_0000000141E0B608 / 1000000); }

// The view's own layout, so that the leading pool can be picked here.
struct ViewParts_14059BA10
{
    std::tuple<Storage<First_14059BA10>*, Storage<Second_14059BA10>*, Storage<Third_14059BA10>*> tPools;   // 0x00
    std::tuple<> tFilter;                   // 0x18
    const Set* pSmallest;                   // 0x20

    ViewParts_14059BA10(Storage<First_14059BA10>& a, Storage<Second_14059BA10>& b, Storage<Third_14059BA10>& c) : tPools(&a, &b, &c) {}
};

// 0x0000000140597BD0
void sub_0000000140597BD0()
{
    if (g_0000000141C81558 >= Frame())
        return;
    void* const pRegistry = sub_000000014066B4D0();
    {
        auto& tA = static_cast<Registry_140524590*>(pRegistry)->Assure();
        auto& tB = static_cast<Registry_140175400*>(pRegistry)->Assure();
        auto& tC = static_cast<Registry_140173C70*>(pRegistry)->sub_000000014051F3D0();
        ViewParts_14059BA10 tView(tA, tB, tC);
        tView.pSmallest = (std::max)({ (const Set*)&tA, (const Set*)&tB, (const Set*)&tC },
            [](const Set* a, const Set* b) { const auto n = b->size(); return n < a->size(); });   // the one with the fewest entities
        sub_000000014059BA10(reinterpret_cast<const View_14059BA10*>(&tView));
    }
    {
        auto& tA = static_cast<Registry_14051F7F0*>(pRegistry)->Assure();
        auto& tB = static_cast<Registry_140511600*>(pRegistry)->Assure();
        const View_14059BD50 tView(tA, tB);
        sub_000000014059BD50(&tView);
    }
    g_0000000141C81558 = Frame();
}
