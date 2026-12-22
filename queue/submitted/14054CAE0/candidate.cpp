// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14054CAE0
{
    char aData[0x10];
};
using Pool_14054CAE0 = entt::basic_storage<Entity, Component_14054CAE0>;

struct Registry_1405805A0
{
    Pool_14054CAE0& Assure();   // 0x00000001405805A0
};

// 0x000000014054CAE0
Component_14054CAE0* sub_000000014054CAE0(Registry_1405805A0* pRegistry, Entity nEntity)
{
    Pool_14054CAE0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
