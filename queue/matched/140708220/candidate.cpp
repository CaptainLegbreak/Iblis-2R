// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140708220
{
    char aData[0x4];
};
using Pool_140708220 = entt::basic_storage<Entity, Component_140708220>;

struct Registry_1406F7CF0
{
    Pool_140708220& Assure();   // 0x00000001406F7CF0
};

// 0x0000000140708220
Component_140708220* sub_0000000140708220(Registry_1406F7CF0* pRegistry, Entity nEntity)
{
    Pool_140708220* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
