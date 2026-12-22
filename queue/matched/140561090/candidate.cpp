// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140561090
{
    char aData[0x28];
};
using Pool_140561090 = entt::basic_storage<Entity, Component_140561090>;

struct Registry_140593130
{
    Pool_140561090& Assure();   // 0x0000000140593130
};

// 0x0000000140561090
Component_140561090* sub_0000000140561090(Registry_140593130* pRegistry, Entity nEntity)
{
    Pool_140561090* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
