// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404F2610
{
    char aData[0x28];
};
using Pool_1404F2610 = entt::basic_storage<Entity, Component_1404F2610>;

struct Registry_1405247A0
{
    Pool_1404F2610& Assure();   // 0x00000001405247A0
};

// 0x00000001404F2610
Component_1404F2610* sub_00000001404F2610(Registry_1405247A0* pRegistry, Entity nEntity)
{
    Pool_1404F2610* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
