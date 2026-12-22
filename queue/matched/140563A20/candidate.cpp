// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140563A20
{
    char aData[0x250];
};
using Pool_140563A20 = entt::basic_storage<Entity, Component_140563A20>;

struct Registry_140593820
{
    Pool_140563A20& Assure();   // 0x0000000140593820
};

// 0x0000000140563A20
Component_140563A20* sub_0000000140563A20(Registry_140593820* pRegistry, Entity nEntity)
{
    Pool_140563A20* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
