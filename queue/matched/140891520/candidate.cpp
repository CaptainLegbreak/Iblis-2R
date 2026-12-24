// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140891520
{
    unsigned long long aData[23];
};

using View_140891520 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140891520>;

struct Registry_140891520
{
    entt::storage_traits<entt::entity, Component_140891520>::storage_type* Assure();   // 0x0000000140849150

    View_140891520 View() { return { *Assure() }; }
};

struct Entry_140891520;

struct Loader_140891520
{
    Registry_140891520* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140891520* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140891520
{
    Loader_140891520* pLoader;                  // 0x00
    Entry_140891520** ppNext;                   // 0x08
    Loader_140891520** ppSelf;                       // 0x10

    // noalias (non-original): link-time code generation knew that the visit keeps no pointer to its arguments.
    __declspec(noalias) void operator()(const entt::entity& entity, Component_140891520& tComponent) const;   // 0x0000000140898E40
};

// 0x0000000140891520
void sub_0000000140891520(Loader_140891520* pLoader)
{
    Loader_140891520* pSelf = pLoader;
    Entry_140891520* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140891520{ pLoader, &pNext, &pSelf });
}
