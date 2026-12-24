// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404DEC50
{
    char aData[0xD0];
};
using Pool_1404DEC50 = entt::basic_storage<Entity, Component_1404DEC50>;

struct Registry_140512370
{
    Pool_1404DEC50& Assure();   // 0x0000000140512370
};

// 0x00000001404DEC50
Component_1404DEC50* sub_00000001404DEC50(Registry_140512370* pRegistry, Entity nEntity)
{
    Pool_1404DEC50* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
