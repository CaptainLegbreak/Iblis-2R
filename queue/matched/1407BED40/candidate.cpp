// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include "entt/entt.hpp"

struct Component_1407BED40
{
    unsigned long long aData[12];
};

using View_1407BED40 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1407BED40>;

struct Registry_1407BED40
{
    entt::storage_traits<entt::entity, Component_1407BED40>::storage_type* Assure();   // 0x000000014051F3D0

    View_1407BED40 View() { return { *Assure() }; }
};

struct Entry_1407BED40;

struct Loader_1407BED40
{
    Registry_1407BED40* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1407BED40* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visit_1407BED40
{
    Loader_1407BED40* pLoader;                  // 0x00
    Entry_1407BED40** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_1407BED40& tComponent) const;   // 0x00000001407C81D0
};

// 0x00000001407BED40
void sub_00000001407BED40(Loader_1407BED40* pLoader)
{
    Entry_1407BED40* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visit_1407BED40{ pLoader, &pNext });
}
