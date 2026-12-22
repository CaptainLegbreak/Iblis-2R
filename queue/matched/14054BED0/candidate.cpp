// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14054BED0
{
    char aData[0x10];
};
using Pool_14054BED0 = entt::basic_storage<Entity, Component_14054BED0>;

struct Registry_140580010
{
    Pool_14054BED0& Assure();   // 0x0000000140580010
};

// 0x000000014054BED0
Component_14054BED0* sub_000000014054BED0(Registry_140580010* pRegistry, Entity nEntity)
{
    Pool_14054BED0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
