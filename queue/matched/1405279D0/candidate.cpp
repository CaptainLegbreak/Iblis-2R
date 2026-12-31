// iblis: std:c++17
// EnTT 3.6 (MIT) basic_group::each of an owning group: calls the visitor for every entity of the group.
#define ENTT_PAGE_SIZE 1024
#include <entt/entt.hpp>

struct Component_140511810 { char a00[0x60]; };
struct Component_140511600 { char a00[0x10]; };
struct Component_1404CD870 {};
struct Component_14051F5E0 { char a00[8]; };

// The visitor's own code stands out of line.
struct Visit_1405279D0
{
    void* pRegistry;                        // 0x00
    void* pOwner;                           // 0x08

    void operator()(const entt::entity& nEntity, Component_140511810& tFirst, Component_140511600& tSecond) const;   // 0x0000000140546370
};

// 0x00000001405279D0
template void entt::basic_group<entt::entity, entt::exclude_t<Component_14051F5E0>, entt::get_t<>, Component_140511810, Component_140511600, Component_1404CD870>::each<Visit_1405279D0>(Visit_1405279D0) const;
