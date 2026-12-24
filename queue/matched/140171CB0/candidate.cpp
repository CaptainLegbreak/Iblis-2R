// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140171CB0
{
    char aData[0x250];
};
using Pool_140171CB0 = entt::basic_storage<Entity, Component_140171CB0>;

struct Registry_140174060
{
    Pool_140171CB0& Assure();   // 0x0000000140174060
};

// 0x0000000140171CB0
Component_140171CB0* sub_0000000140171CB0(Registry_140174060* pRegistry, Entity nEntity)
{
    Pool_140171CB0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
