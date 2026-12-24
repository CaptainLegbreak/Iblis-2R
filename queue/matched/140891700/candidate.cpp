// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140891700
{
    unsigned long long aData[5];
};

using View_140891700 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140891700>;

struct Registry_140891700
{
    entt::storage_traits<entt::entity, Component_140891700>::storage_type* Assure();   // 0x00000001408499F0

    View_140891700 View() { return { *Assure() }; }
};

struct Entry_140891700;

struct Loader_140891700
{
    Registry_140891700* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140891700* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140891700
{
    Loader_140891700* pLoader;                  // 0x00
    Entry_140891700** ppNext;                   // 0x08
    Loader_140891700** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140891700& tComponent) const;   // 0x0000000140897EF0
};

// 0x0000000140891700
void sub_0000000140891700(Loader_140891700* pLoader)
{
    Loader_140891700* pSelf = pLoader;
    Entry_140891700* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140891700{ pLoader, &pNext, &pSelf });
}
