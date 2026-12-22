// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140557650
{
    char aData[0x20];
};
using Pool_140557650 = entt::basic_storage<Entity, Component_140557650>;

struct Registry_14058E5E0
{
    Pool_140557650& Assure();   // 0x000000014058E5E0
};

// 0x0000000140557650
Component_140557650* sub_0000000140557650(Registry_14058E5E0* pRegistry, Entity nEntity)
{
    Pool_140557650* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
