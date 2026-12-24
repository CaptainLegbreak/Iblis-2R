// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_140891F50
{
    unsigned long long aData[41];
};

using View_140891F50 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_140891F50>;

struct Registry_140891F50
{
    entt::storage_traits<entt::entity, Component_140891F50>::storage_type* Assure();   // 0x0000000140847A50

    View_140891F50 View() { return { *Assure() }; }
};

struct Entry_140891F50;

struct Loader_140891F50
{
    Registry_140891F50* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_140891F50* pEntries;                  // 0x10
};

// The functor each() calls: the loader, where its search goes on, and the loader again by reference.
struct Visit_140891F50
{
    Loader_140891F50* pLoader;                  // 0x00
    Entry_140891F50** ppNext;                   // 0x08
    Loader_140891F50** ppSelf;                       // 0x10

    void operator()(entt::entity entity, Component_140891F50& tComponent) const;   // 0x00000001408984F0
};

// 0x0000000140891F50
void sub_0000000140891F50(Loader_140891F50* pLoader)
{
    Loader_140891F50* pSelf = pLoader;
    Entry_140891F50* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_140891F50{ pLoader, &pNext, &pSelf });
}
