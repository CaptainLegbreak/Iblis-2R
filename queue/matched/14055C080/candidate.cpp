// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14055C080
{
    char aData[0x28];
};
using Pool_14055C080 = entt::basic_storage<Entity, Component_14055C080>;

struct Registry_14058F390
{
    Pool_14055C080& Assure();   // 0x000000014058F390
};

// 0x000000014055C080
Component_14055C080* sub_000000014055C080(Registry_14058F390* pRegistry, Entity nEntity)
{
    Pool_14055C080* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
