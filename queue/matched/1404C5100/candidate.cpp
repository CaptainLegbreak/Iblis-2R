// iblis: std:c++17
// EnTT 3.6 (MIT): removes every component of an entity.
#include <intrin.h>
#include <cstdint>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001404C5100
void sub_00000001404C5100(entt::registry* pRegistry, const entt::entity nEntity)
{
    pRegistry->remove_all(nEntity);
}
