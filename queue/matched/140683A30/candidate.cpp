// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140683A30
{
    unsigned long long aData[12];
};

using View_140683A30 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140683A30>;

struct Registry_140683A30
{
    entt::storage_traits<entt::entity, Component_140683A30>::storage_type* Assure();   // 0x0000000140536950

    View_140683A30 View() { return { *Assure() }; }
};

struct Entry_140683A30;

struct Loader_140683A30
{
    Registry_140683A30* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140683A30* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_140683A30
{
    Loader_140683A30* pLoader;                  // 0x00
    Entry_140683A30** ppNext;                   // 0x08
};

// std::apply(tVisit, tPack), which stayed out of line with the functor's body inside it.
struct Visit_14068B200
{
    void Visit(std::tuple<entt::entity, Component_140683A30&> tItem) const;   // 0x000000014068B200
    // iblis: differs the pair is passed by value: the same pointer in rdx, made before the pair is filled in
};

// Hands the pair on by value.
inline void Call(const Visit_140683A30& tVisit, std::tuple<entt::entity, Component_140683A30&> tPack)
{
    reinterpret_cast<const Visit_14068B200&>(tVisit).Visit(std::move(tPack));
}
// basic_view::each, with that call named.
inline void Each_140683A30(const View_140683A30& view, Visit_140683A30 tVisit)
{
    for (const auto tPack : view.each())
        Call(tVisit, tPack);
}

// 0x0000000140683A30
void sub_0000000140683A30(Loader_140683A30* pLoader)
{
    Entry_140683A30* pNext = pLoader->pEntries;
    Each_140683A30(pLoader->pRegistry->View(), Visit_140683A30{ pLoader, &pNext });
}
