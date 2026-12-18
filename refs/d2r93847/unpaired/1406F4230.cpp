// The 32-bit id of the EnTT meta type node 0x14071A940 resolves (meta.hpp line 389 asserts the node).
#include "D2Assert.h"

struct sub_00000001406F4230_Node
{
    unsigned int nId;                                // +0x00
};

sub_00000001406F4230_Node* sub_000000014071A940();   // 0x000000014071A940

// 0x00000001406F4230
unsigned int sub_00000001406F4230(void* pUnused)
{
    sub_00000001406F4230_Node* pNode = sub_000000014071A940();
#line 389 "package_cache\\entt\\3.6.0.2\\src\\entt\\meta\\meta.hpp"
    D2_ASSERT(pNode);
    return pNode->nId;
}
