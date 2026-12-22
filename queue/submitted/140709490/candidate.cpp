// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140709490
{
    int aData[1];
};

using View_140709490 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140709490>;

struct Registry_140709490
{
    entt::storage_traits<entt::entity, Component_140709490>::storage_type* Assure();   // 0x00000001406F7F00

    View_140709490 View() { return { *Assure() }; }
};

struct Entry_140709490;

struct Loader_140709490
{
    Registry_140709490* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140709490* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140709490
{
    Loader_140709490* pLoader;                  // 0x00
    Entry_140709490** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140709490& tComponent) const;   // 0x000000014070A510
};

// 0x0000000140709490
void sub_0000000140709490(Loader_140709490* pLoader)
{
    Entry_140709490* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140709490{ pLoader, &pNext, &bFound });
}
