// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14055C160
{
    char aData[0xC];
};
using Pool_14055C160 = entt::basic_storage<Entity, Component_14055C160>;

struct Registry_14058F7B0
{
    Pool_14055C160& Assure();   // 0x000000014058F7B0
};

// 0x000000014055C160
Component_14055C160* sub_000000014055C160(Registry_14058F7B0* pRegistry, Entity nEntity)
{
    Pool_14055C160* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
