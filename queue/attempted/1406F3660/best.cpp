// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each for one component: calls a functor with each entity and
// its component, last first.
// iblis: std:c++17
#include <cstdint>
#include <tuple>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace entt { enum class entity : std::uint32_t; }
struct Component_1406F3660;
struct Visitor_1406F3660;

// std::apply for the visit, which basic_view::each calls and the original keeps out of line.
namespace std
{
inline void apply(Visitor_1406F3660& tVisit, const std::tuple<entt::entity, Component_1406F3660&>& tPack);
}

#include "entt/entt.hpp"

struct Component_1406F3660
{
    unsigned long long aData[12];
};

using View_1406F3660 = entt::basic_view<entt::entity, entt::exclude_t<>, Component_1406F3660>;

struct Registry_1406F3660
{
    entt::storage_traits<entt::entity, Component_1406F3660>::storage_type* Assure();   // 0x00000001405A5280

    View_1406F3660 View() { return { *Assure() }; }
};

struct Entry_1406F3660;

struct Loader_1406F3660
{
    Registry_1406F3660* pRegistry;              // 0x00
    void* p08;                                  // 0x08
    Entry_1406F3660* pEntries;                  // 0x10
};

// The functor each() calls: the loader, and where its search goes on.
struct Visitor_1406F3660
{
    Loader_1406F3660* pLoader;                  // 0x00
    Entry_1406F3660** ppNext;                   // 0x08

    void operator()(entt::entity entity, Component_1406F3660& tComponent) const;
    __declspec(noalias) static void Visit(const Visitor_1406F3660& tVisit, const std::tuple<entt::entity, Component_1406F3660&>& tPack);   // 0x00000001406FAE30
};

inline void std::apply(Visitor_1406F3660& tVisit, const std::tuple<entt::entity, Component_1406F3660&>& tPack)
{
    Visitor_1406F3660::Visit(tVisit, tPack);
    _ReadWriteBarrier();
}

// 0x00000001406F3660
void sub_00000001406F3660(Loader_1406F3660* pLoader)
{
    Entry_1406F3660* pNext = pLoader->pEntries;
    pLoader->pRegistry->View().each(Visitor_1406F3660{ pLoader, &pNext });
}
