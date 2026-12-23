// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1406F3660
{
    unsigned long long aData[12];
};

using View_1406F3660 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1406F3660>;

struct Registry_1406F3660
{
    entt::storage_traits<entt::entity, Component_1406F3660>::storage_type* Assure();   // 0x00000001405A5280

    View_1406F3660 View() { return { *Assure() }; }
};

struct Entry_1406F3660;

struct Loader_1406F3660
{
    Registry_1406F3660* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1406F3660* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_1406F3660
{
    Loader_1406F3660* pLoader;                  // 0x00
    Entry_1406F3660** ppNext;                   // 0x08
};

// std::apply(tVisit, tPack), which stayed out of line with the functor's body inside it.
struct Visit_1406FAE30
{
    void Visit(std::tuple<entt::entity, Component_1406F3660&> tItem) const;   // 0x00000001406FAE30
    // iblis: differs the pair is passed by value: the same pointer in rdx, made before the pair is filled in
};

// Hands the pair on by value.
inline void Call(const Visit_1406F3660& tVisit, std::tuple<entt::entity, Component_1406F3660&> tPack)
{
    reinterpret_cast<const Visit_1406FAE30&>(tVisit).Visit(std::move(tPack));
}
// basic_view::each, with that call named.
inline void Each_1406F3660(const View_1406F3660& view, Visit_1406F3660 tVisit)
{
    for (const auto tPack : view.each())
        Call(tVisit, tPack);
}

// 0x00000001406F3660
void sub_00000001406F3660(Loader_1406F3660* pLoader)
{
    Entry_1406F3660* pNext = pLoader->pEntries;
    Each_1406F3660(pLoader->pRegistry->View(), Visit_1406F3660{ pLoader, &pNext });
}
