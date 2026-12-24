// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404F4FD0
{
    char aData[0x250];
};
using Pool_1404F4FD0 = entt::basic_storage<Entity, Component_1404F4FD0>;

struct Registry_140524E90
{
    Pool_1404F4FD0& Assure();   // 0x0000000140524E90
};

// 0x00000001404F4FD0
Component_1404F4FD0* sub_00000001404F4FD0(Registry_140524E90* pRegistry, Entity nEntity)
{
    Pool_1404F4FD0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
