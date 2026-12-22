// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14055C660
{
    char aData[0x88];
};
using Pool_14055C660 = entt::basic_storage<Entity, Component_14055C660>;

struct Registry_14053B080
{
    Pool_14055C660& Assure();   // 0x000000014053B080
};

// 0x000000014055C660
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity)
{
    Pool_14055C660* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
