// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140838540
{
    unsigned long long aData[61];
};

using View_140838540 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140838540>;

struct Registry_140838540
{
    entt::storage_traits<entt::entity, Component_140838540>::storage_type* Assure();   // 0x0000000140539F80

    View_140838540 View() { return { *Assure() }; }
};

struct Entry_140838540;

struct Loader_140838540
{
    Registry_140838540* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140838540* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_140838540
{
    Loader_140838540* pLoader;                  // 0x00
    Entry_140838540** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_140838540& tComponent) const;   // 0x00000001408517E0
};

// 0x0000000140838540
void sub_0000000140838540(Loader_140838540* pLoader)
{
    Entry_140838540* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140838540{ pLoader, &pNext });
}
