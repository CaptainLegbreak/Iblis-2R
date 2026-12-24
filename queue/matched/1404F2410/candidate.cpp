// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404F2410
{
    char aData[0xA0];
};
using Pool_1404F2410 = entt::basic_storage<Entity, Component_1404F2410>;

struct Registry_140524380
{
    Pool_1404F2410& Assure();   // 0x0000000140524380
};

// 0x00000001404F2410
Component_1404F2410* sub_00000001404F2410(Registry_140524380* pRegistry, Entity nEntity)
{
    Pool_1404F2410* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
