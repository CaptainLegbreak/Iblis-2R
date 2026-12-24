// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140699840
{
    int aData[1];
};

using View_140699840 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140699840>;

struct Registry_140699840
{
    entt::storage_traits<entt::entity, Component_140699840>::storage_type* Assure();   // 0x00000001406882D0

    View_140699840 View() { return { *Assure() }; }
};

struct Entry_140699840;

struct Loader_140699840
{
    Registry_140699840* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140699840* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140699840
{
    Loader_140699840* pLoader;                  // 0x00
    Entry_140699840** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140699840& tComponent) const;   // 0x000000014069A8C0
};

// 0x0000000140699840
void sub_0000000140699840(Loader_140699840* pLoader)
{
    Entry_140699840* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140699840{ pLoader, &pNext, &bFound });
}
