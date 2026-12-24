// iblis: std:c++17
#include <algorithm>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Owner_140709360;
struct Component_14058BCB0
{
    Owner_140709360* pOwner;                   // 0x00
};
template<> template<> entt::storage_traits<entt::entity, Component_14058BCB0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_14058BCB0>();   // 0x000000014058BCB0
template<> void entt::basic_registry<entt::entity>::remove_all(const entt::entity nEntity);   // 0x00000001405339A0

// Destroys the entity that stands for an object.
// 0x0000000140709360
void sub_0000000140709360(entt::registry* pRegistry, Owner_140709360* pOwner)
{
    entt::entity nFound = entt::null;
    const auto tView = pRegistry->view<Component_14058BCB0>();
    for (const auto nEntity : tView)
    {
        if (tView.get<Component_14058BCB0>(nEntity).pOwner == pOwner)
        {
            nFound = nEntity;
            break;
        }
    }
    if (nFound != entt::null)
        pRegistry->destroy(nFound);
}
