// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_14059B8B0
{
    unsigned long long aData[214];
};

using View_14059B8B0 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_14059B8B0>;

struct Registry_14059B8B0
{
    entt::storage_traits<entt::entity, Component_14059B8B0>::storage_type* Assure();   // 0x0000000140536F80

    View_14059B8B0 View() { return { *Assure() }; }
};

struct Entry_14059B8B0;

struct Loader_14059B8B0
{
    Registry_14059B8B0* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_14059B8B0* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_14059B8B0
{
    Loader_14059B8B0* pLoader;                  // 0x00
    Entry_14059B8B0** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_14059B8B0& tComponent) const;   // 0x000000014059C980
};

// 0x000000014059B8B0
void sub_000000014059B8B0(Loader_14059B8B0* pLoader)
{
    Entry_14059B8B0* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_14059B8B0{ pLoader, &pNext });
}
