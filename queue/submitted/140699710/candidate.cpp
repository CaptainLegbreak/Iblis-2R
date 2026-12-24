// iblis: std:c++17
#include <algorithm>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Owner_140699710;
struct Component_14051D2E0
{
    Owner_140699710* pOwner;                   // 0x00
};
template<> template<> entt::storage_traits<entt::entity, Component_14051D2E0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14051D2E0>();   // 0x000000014051D2E0
template<> void entt::basic_registry<entt::entity>::remove_all(const entt::entity nEntity);   // 0x00000001404C5100

// Destroys the entity that stands for an object.
// 0x0000000140699710
void sub_0000000140699710(entt::registry* pRegistry, Owner_140699710* pOwner)
{
    entt::entity nFound = entt::null;
    const auto tView = pRegistry->view<Component_14051D2E0>();
    for (const auto nEntity : tView)
    {
        if (tView.get<Component_14051D2E0>(nEntity).pOwner == pOwner)
        {
            nFound = nEntity;
            break;
        }
    }
    if (nFound != entt::null)
        pRegistry->destroy(nFound);
}
