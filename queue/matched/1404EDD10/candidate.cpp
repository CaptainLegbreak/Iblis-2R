// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_1404EDD10
{
    char aData[0x88];
};
using Pool_1404EDD10 = entt::basic_storage<Entity, Component_1404EDD10>;

struct Registry_1404CC7E0
{
    Pool_1404EDD10& Assure();   // 0x00000001404CC7E0
};

// 0x00000001404EDD10
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity)
{
    Pool_1404EDD10* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
