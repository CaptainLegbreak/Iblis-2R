// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140556B20
{
    char aData[0x68];
};
using Pool_140556B20 = entt::basic_storage<Entity, Component_140556B20>;

struct Registry_14058DB90
{
    Pool_140556B20& Assure();   // 0x000000014058DB90
};

// 0x0000000140556B20
Component_140556B20* sub_0000000140556B20(Registry_14058DB90* pRegistry, Entity nEntity)
{
    Pool_140556B20* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
