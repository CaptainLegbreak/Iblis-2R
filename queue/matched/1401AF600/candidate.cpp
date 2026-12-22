// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1401AF600
{
    char aData[0x250];
};
using Pool_1401AF600 = entt::basic_storage<Entity, Component_1401AF600>;

struct Registry_1401B19B0
{
    Pool_1401AF600& Assure();   // 0x00000001401B19B0
};

// 0x00000001401AF600
Component_1401AF600* sub_00000001401AF600(Registry_1401B19B0* pRegistry, Entity nEntity)
{
    Pool_1401AF600* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
