// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1406985D0
{
    char aData[0x4];
};
using Pool_1406985D0 = entt::basic_storage<Entity, Component_1406985D0>;

struct Registry_1406880C0
{
    Pool_1406985D0& Assure();   // 0x00000001406880C0
};

// 0x00000001406985D0
Component_1406985D0* sub_00000001406985D0(Registry_1406880C0* pRegistry, Entity nEntity)
{
    Pool_1406985D0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
