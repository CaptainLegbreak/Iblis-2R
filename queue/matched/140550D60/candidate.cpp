// iblis: std:c++17
// EnTT: an owning group's handler, from the published header: when the entity has lost the component that kept it out, moves it into the group.
#define ENTT_PAGE_SIZE 1024
#include <entt/entt.hpp>

// The library's own body, inlined for every pool of the group.
template<> __forceinline void entt::basic_sparse_set<entt::entity>::swap(const entt::entity lhs, const entt::entity rhs)
{
    const auto from = index(lhs);
    const auto to = index(rhs);
    std::swap(sparse[page(lhs)][offset(lhs)], sparse[page(rhs)][offset(rhs)]);
    std::swap(packed[from], packed[to]);
    swap_at(from, to);
}

struct Component_140511810 { char aData[8]; };
struct Component_140511600 { char aData[8]; };
struct Component_1404CD870 { char aData[8]; };
struct Component_14051F5E0 { char aData[8]; };

template<> template<> entt::storage_traits<entt::entity, Component_140511810>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140511810>();   // 0x0000000140511810
template<> template<> entt::storage_traits<entt::entity, Component_140511600>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140511600>();   // 0x0000000140511600
template<> template<> entt::storage_traits<entt::entity, Component_1404CD870>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1404CD870>();   // 0x00000001404CD870
template<> template<> entt::storage_traits<entt::entity, Component_14051F5E0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14051F5E0>();   // 0x000000014051F5E0

// 0x0000000140550D60
template void entt::basic_registry<entt::entity>::group_handler<entt::exclude_t<Component_14051F5E0>, entt::get_t<>, Component_140511810, Component_140511600, Component_1404CD870>::maybe_valid_if<Component_14051F5E0>(entt::basic_registry<entt::entity>&, const entt::entity);
