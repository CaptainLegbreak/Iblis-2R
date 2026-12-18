// 0x00000001417F8900  package_cache\bgs-sdk\6.3.1\src\low\rpc\rpc_system.cpp
// bgs-sdk 6.3.1 (Battle.net): the RPC system singleton (0x143BF6D08), asserted to exist.
#include "D2Assert.h"

struct RpcSystem;

extern RpcSystem* g_0000000143BF6D08;   // 0x0000000143BF6D08

// 0x00000001417F8900
RpcSystem* sub_00000001417F8900()
{
#line 46 "package_cache\\bgs-sdk\\6.3.1\\src\\low\\rpc\\rpc_system.cpp"
    D2_ASSERT(g_0000000143BF6D08);
    return g_0000000143BF6D08;
}
