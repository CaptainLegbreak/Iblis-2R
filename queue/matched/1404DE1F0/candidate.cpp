// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404DE1F0
{
    char aData[0xD0];
};
using Pool_1404DE1F0 = entt::basic_storage<Entity, Component_1404DE1F0>;

struct Registry_140175400
{
    Pool_1404DE1F0& Assure();   // 0x0000000140175400
};

// 0x00000001404DE1F0
Component_1404DE1F0* sub_00000001404DE1F0(Registry_140175400* pRegistry, Entity nEntity)
{
    Pool_1404DE1F0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
