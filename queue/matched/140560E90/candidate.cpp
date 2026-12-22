// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140560E90
{
    char aData[0xA0];
};
using Pool_140560E90 = entt::basic_storage<Entity, Component_140560E90>;

struct Registry_140592D10
{
    Pool_140560E90& Assure();   // 0x0000000140592D10
};

// 0x0000000140560E90
Component_140560E90* sub_0000000140560E90(Registry_140592D10* pRegistry, Entity nEntity)
{
    Pool_140560E90* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
