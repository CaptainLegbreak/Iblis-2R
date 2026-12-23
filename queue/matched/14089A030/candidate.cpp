// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14089A030
{
    unsigned long long aData[6];
};

using View_14089A030 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14089A030>;

struct Registry_14089A030
{
    entt::storage_traits<entt::entity, Component_14089A030>::storage_type* Assure();   // 0x000000014053BC10

    View_14089A030 View() { return { *Assure() }; }
};

struct Entry_14089A030;

struct Loader_14089A030
{
    Registry_14089A030* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14089A030* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_14089A030
{
    Loader_14089A030* pLoader;                  // 0x00
    Entry_14089A030** ppNext;                   // 0x08
};

// std::apply(tVisit, tPack), which stayed out of line with the functor's body inside it.
struct Visit_1408C2B60
{
    void Visit(std::tuple<entt::entity, Component_14089A030&> tItem) const;   // 0x00000001408C2B60
    // iblis: differs the pair is passed by value: the same pointer in rdx, made before the pair is filled in
};

// Hands the pair on by value.
inline void Call(const Visit_14089A030& tVisit, std::tuple<entt::entity, Component_14089A030&> tPack)
{
    reinterpret_cast<const Visit_1408C2B60&>(tVisit).Visit(std::move(tPack));
}
// basic_view::each, with that call named.
inline void Each_14089A030(const View_14089A030& view, Visit_14089A030 tVisit)
{
    for (const auto tPack : view.each())
        Call(tVisit, tPack);
}

// 0x000000014089A030
void sub_000000014089A030(Loader_14089A030* pLoader)
{
    Entry_14089A030* pNext = pLoader->pEntries;
    Each_14089A030(pLoader->pRegistry->View(), Visit_14089A030{ pLoader, &pNext });
}
