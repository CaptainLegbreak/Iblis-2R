// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404E8210
{
    char aData[0x10];
};
using Pool_1404E8210 = entt::basic_storage<Entity, Component_1404E8210>;

struct Registry_14051EFB0
{
    Pool_1404E8210& Assure();   // 0x000000014051EFB0
};

// 0x00000001404E8210
Component_1404E8210* sub_00000001404E8210(Registry_14051EFB0* pRegistry, Entity nEntity)
{
    Pool_1404E8210* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
