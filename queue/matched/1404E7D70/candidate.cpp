// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404E7D70
{
    char aData[0x6A0];
};
using Pool_1404E7D70 = entt::basic_storage<Entity, Component_1404E7D70>;

struct Registry_14051E9A0
{
    Pool_1404E7D70& Assure();   // 0x000000014051E9A0
};

// 0x00000001404E7D70
Component_1404E7D70* sub_00000001404E7D70(Registry_14051E9A0* pRegistry, Entity nEntity)
{
    Pool_1404E7D70* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
