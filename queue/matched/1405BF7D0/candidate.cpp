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

struct Component_140580220 { char aData[8]; };
struct Component_140580010 { char aData[8]; };
struct Component_14053C110 { char aData[8]; };
struct Component_14058DFB0 { char aData[8]; };

template<> template<> entt::storage_traits<entt::entity, Component_140580220>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140580220>();   // 0x0000000140580220
template<> template<> entt::storage_traits<entt::entity, Component_140580010>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140580010>();   // 0x0000000140580010
template<> template<> entt::storage_traits<entt::entity, Component_14053C110>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14053C110>();   // 0x000000014053C110
template<> template<> entt::storage_traits<entt::entity, Component_14058DFB0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14058DFB0>();   // 0x000000014058DFB0

// 0x00000001405BF7D0
template void entt::basic_registry<entt::entity>::group_handler<entt::exclude_t<Component_14058DFB0>, entt::get_t<>, Component_140580220, Component_140580010, Component_14053C110>::maybe_valid_if<Component_14058DFB0>(entt::basic_registry<entt::entity>&, const entt::entity);
