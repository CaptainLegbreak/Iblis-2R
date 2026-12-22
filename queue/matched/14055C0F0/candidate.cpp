// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14055C0F0
{
    char aData[0xD8];
};
using Pool_14055C0F0 = entt::basic_storage<Entity, Component_14055C0F0>;

struct Registry_14058F5A0
{
    Pool_14055C0F0& Assure();   // 0x000000014058F5A0
};

// 0x000000014055C0F0
Component_14055C0F0* sub_000000014055C0F0(Registry_14058F5A0* pRegistry, Entity nEntity)
{
    Pool_14055C0F0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
