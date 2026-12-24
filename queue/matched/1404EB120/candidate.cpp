// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404EB120
{
    char aData[0x28];
};
using Pool_1404EB120 = entt::basic_storage<Entity, Component_1404EB120>;

struct Registry_140520530
{
    Pool_1404EB120& Assure();   // 0x0000000140520530
};

// 0x00000001404EB120
Component_1404EB120* sub_00000001404EB120(Registry_140520530* pRegistry, Entity nEntity)
{
    Pool_1404EB120* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
