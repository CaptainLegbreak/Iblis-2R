// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140628F10
{
    unsigned long long aData[5];
};

using View_140628F10 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140628F10>;

struct Registry_140628F10
{
    entt::storage_traits<entt::entity, Component_140628F10>::storage_type* Assure();   // 0x000000014063A830

    View_140628F10 View() { return { *Assure() }; }
};

struct Entry_140628F10;

struct Loader_140628F10
{
    Registry_140628F10* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140628F10* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and a flag.
struct Visit_140628F10
{
    Loader_140628F10* pLoader;                  // 0x00
    Entry_140628F10** ppNext;                   // 0x08
    bool* pbFound;                              // 0x10

    void operator()(entt::entity entity, Component_140628F10& tComponent) const;   // 0x000000014063BA00
};

// 0x0000000140628F10
void sub_0000000140628F10(Loader_140628F10* pLoader)
{
    Entry_140628F10* pNext = pLoader->pEntries;
    bool bFound = false;
    pLoader->pRegistry->View().each(Visit_140628F10{ pLoader, &pNext, &bFound });
}
