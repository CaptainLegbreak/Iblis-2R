// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1408911F0
{
    unsigned long long aData[90];
};

using View_1408911F0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1408911F0>;

struct Registry_1408911F0
{
    entt::storage_traits<entt::entity, Component_1408911F0>::storage_type* Assure();   // 0x0000000140848630

    View_1408911F0 View() { return { *Assure() }; }
};

struct Entry_1408911F0;

struct Loader_1408911F0
{
    Registry_1408911F0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1408911F0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_1408911F0
{
    Loader_1408911F0* pLoader;                  // 0x00
    Entry_1408911F0** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_1408911F0& tComponent) const;   // 0x00000001408973F0
};

// 0x00000001408911F0
void sub_00000001408911F0(Loader_1408911F0* pLoader)
{
    Entry_1408911F0* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_1408911F0{ pLoader, &pNext, &bFound });
}
