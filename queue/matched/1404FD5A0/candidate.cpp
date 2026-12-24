// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404FD5A0
{
    char aData[0xD8];
};
using Pool_1404FD5A0 = entt::basic_storage<Entity, Component_1404FD5A0>;

struct Registry_140526CE0
{
    Pool_1404FD5A0& Assure();   // 0x0000000140526CE0
};

// 0x00000001404FD5A0
Component_1404FD5A0* sub_00000001404FD5A0(Registry_140526CE0* pRegistry, Entity nEntity)
{
    Pool_1404FD5A0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
