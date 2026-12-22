// iblis: std:c++17
// EnTT: basic_registry::try_get<Component>, from the published header; the pool comes from the out-of-line assure.
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>

enum class Entity : unsigned int {};
struct Component_14056BFB0
{
    char aData[0xD8];
};
using Pool_14056BFB0 = entt::basic_storage<Entity, Component_14056BFB0>;

struct Registry_140595610
{
    Pool_14056BFB0& Assure();   // 0x0000000140595610
};

// 0x000000014056BFB0
Component_14056BFB0* sub_000000014056BFB0(Registry_140595610* pRegistry, Entity nEntity)
{
    Pool_14056BFB0* pPool = &pRegistry->Assure();
    return pPool->contains(nEntity) ? &pPool->get(nEntity) : nullptr;
}
