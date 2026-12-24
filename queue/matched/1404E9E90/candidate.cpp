// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404E9E90
{
    char aData[0x68];
};
using Pool_1404E9E90 = entt::basic_storage<Entity, Component_1404E9E90>;

struct Registry_14051FE20
{
    Pool_1404E9E90& Assure();   // 0x000000014051FE20
};

// 0x00000001404E9E90
Component_1404E9E90* sub_00000001404E9E90(Registry_14051FE20* pRegistry, Entity nEntity)
{
    Pool_1404E9E90* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
