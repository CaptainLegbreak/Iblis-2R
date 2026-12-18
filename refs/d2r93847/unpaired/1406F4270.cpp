// The 32-bit id of the EnTT meta type node 0x14071AA20 resolves (meta.hpp line 389 asserts the node).
#include "D2Assert.h"

struct sub_00000001406F4270_Node
{
    unsigned int nId;                                // +0x00
};

sub_00000001406F4270_Node* sub_000000014071AA20();   // 0x000000014071AA20

// 0x00000001406F4270
unsigned int sub_00000001406F4270(void* pUnused)
{
    sub_00000001406F4270_Node* pNode = sub_000000014071AA20();
#line 389 "package_cache\\entt\\3.6.0.2\\src\\entt\\meta\\meta.hpp"
    D2_ASSERT(pNode);
    return pNode->nId;
}
