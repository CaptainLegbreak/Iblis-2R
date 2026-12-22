// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_140556610
{
    char aData[0x6A0];
};
using Pool_140556610 = entt::basic_storage<Entity, Component_140556610>;

struct Registry_14058D370
{
    Pool_140556610& Assure();   // 0x000000014058D370
};

// 0x0000000140556610
Component_140556610* sub_0000000140556610(Registry_14058D370* pRegistry, Entity nEntity)
{
    Pool_140556610* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
