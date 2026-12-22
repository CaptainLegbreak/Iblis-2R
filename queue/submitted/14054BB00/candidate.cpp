// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14054BB00
{
    char aData[0x30];
};
using Pool_14054BB00 = entt::basic_storage<Entity, Component_14054BB00>;

struct Registry_140548960
{
    Pool_14054BB00& Assure();   // 0x0000000140548960
};

// 0x000000014054BB00
Component_14054BB00* sub_000000014054BB00(Registry_140548960* pRegistry, Entity nEntity)
{
    Pool_14054BB00* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
