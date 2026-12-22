// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140556AB0
{
    char aData[0x10];
};
using Pool_140556AB0 = entt::basic_storage<Entity, Component_140556AB0>;

struct Registry_14058D980
{
    Pool_140556AB0& Assure();   // 0x000000014058D980
};

// 0x0000000140556AB0
Component_140556AB0* sub_0000000140556AB0(Registry_14058D980* pRegistry, Entity nEntity)
{
    Pool_140556AB0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
