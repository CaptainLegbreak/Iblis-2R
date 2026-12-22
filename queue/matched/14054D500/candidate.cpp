// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14054D500
{
    char aData[0xD0];
};
using Pool_14054D500 = entt::basic_storage<Entity, Component_14054D500>;

struct Registry_140580D80
{
    Pool_14054D500& Assure();   // 0x0000000140580D80
};

// 0x000000014054D500
Component_14054D500* sub_000000014054D500(Registry_140580D80* pRegistry, Entity nEntity)
{
    Pool_14054D500* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
