// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1405641E0
{
    char aData[0xD0];
};
using Pool_1405641E0 = entt::basic_storage<Entity, Component_1405641E0>;

struct Registry_140593AE0
{
    Pool_1405641E0& Assure();   // 0x0000000140593AE0
};

// 0x00000001405641E0
Component_1405641E0* sub_00000001405641E0(Registry_140593AE0* pRegistry, Entity nEntity)
{
    Pool_1405641E0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
