// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404ED810
{
    char aData[0xC];
};
using Pool_1404ED810 = entt::basic_storage<Entity, Component_1404ED810>;

struct Registry_140520DE0
{
    Pool_1404ED810& Assure();   // 0x0000000140520DE0
};

// 0x00000001404ED810
Component_1404ED810* sub_00000001404ED810(Registry_140520DE0* pRegistry, Entity nEntity)
{
    Pool_1404ED810* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
