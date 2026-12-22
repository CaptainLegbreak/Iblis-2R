// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1405599C0
{
    char aData[0x28];
};
using Pool_1405599C0 = entt::basic_storage<Entity, Component_1405599C0>;

struct Registry_14058EF00
{
    Pool_1405599C0& Assure();   // 0x000000014058EF00
};

// 0x00000001405599C0
Component_1405599C0* sub_00000001405599C0(Registry_14058EF00* pRegistry, Entity nEntity)
{
    Pool_1405599C0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
