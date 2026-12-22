// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14054C140
{
    char aData[0x60];
};
using Pool_14054C140 = entt::basic_storage<Entity, Component_14054C140>;

struct Registry_140580220
{
    Pool_14054C140& Assure();   // 0x0000000140580220
};

// 0x000000014054C140
Component_14054C140* sub_000000014054C140(Registry_140580220* pRegistry, Entity nEntity)
{
    Pool_14054C140* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
