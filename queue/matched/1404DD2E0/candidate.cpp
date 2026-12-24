// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404DD2E0
{
    char aData[0x30];
};
using Pool_1404DD2E0 = entt::basic_storage<Entity, Component_1404DD2E0>;

struct Registry_1404DA110
{
    Pool_1404DD2E0& Assure();   // 0x00000001404DA110
};

// 0x00000001404DD2E0
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity)
{
    Pool_1404DD2E0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
