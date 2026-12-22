// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140558730
{
    char aData[0x68];
};
using Pool_140558730 = entt::basic_storage<Entity, Component_140558730>;

struct Registry_14058E7F0
{
    Pool_140558730& Assure();   // 0x000000014058E7F0
};

// 0x0000000140558730
Component_140558730* sub_0000000140558730(Registry_14058E7F0* pRegistry, Entity nEntity)
{
    Pool_140558730* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
