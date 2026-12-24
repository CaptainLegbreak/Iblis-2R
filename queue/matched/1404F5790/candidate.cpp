// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404F5790
{
    char aData[0xD0];
};
using Pool_1404F5790 = entt::basic_storage<Entity, Component_1404F5790>;

struct Registry_140525150
{
    Pool_1404F5790& Assure();   // 0x0000000140525150
};

// 0x00000001404F5790
Component_1404F5790* sub_00000001404F5790(Registry_140525150* pRegistry, Entity nEntity)
{
    Pool_1404F5790* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
