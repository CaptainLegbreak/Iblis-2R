// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14055C1D0
{
    char aData[0x18];
};
using Pool_14055C1D0 = entt::basic_storage<Entity, Component_14055C1D0>;

struct Registry_14058F9C0
{
    Pool_14055C1D0& Assure();   // 0x000000014058F9C0
};

// 0x000000014055C1D0
Component_14055C1D0* sub_000000014055C1D0(Registry_14058F9C0* pRegistry, Entity nEntity)
{
    Pool_14055C1D0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
