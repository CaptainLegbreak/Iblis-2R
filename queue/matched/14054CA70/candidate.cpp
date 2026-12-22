// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14054CA70
{
    char aData[0xD0];
};
using Pool_14054CA70 = entt::basic_storage<Entity, Component_14054CA70>;

struct Registry_1401B2D50
{
    Pool_14054CA70& Assure();   // 0x00000001401B2D50
};

// 0x000000014054CA70
Component_14054CA70* sub_000000014054CA70(Registry_1401B2D50* pRegistry, Entity nEntity)
{
    Pool_14054CA70* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
