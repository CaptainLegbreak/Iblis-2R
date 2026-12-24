// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404DE260
{
    char aData[0x10];
};
using Pool_1404DE260 = entt::basic_storage<Entity, Component_1404DE260>;

struct Registry_140511B90
{
    Pool_1404DE260& Assure();   // 0x0000000140511B90
};

// 0x00000001404DE260
Component_1404DE260* sub_00000001404DE260(Registry_140511B90* pRegistry, Entity nEntity)
{
    Pool_1404DE260* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
