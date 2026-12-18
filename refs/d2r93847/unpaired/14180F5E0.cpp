// 0x000000014180F5E0  package_cache\bgs-sdk\6.3.1\src\low\ssl\ssl_impl\schannel\schannel.cpp
// bgs-sdk 6.3.1 (Battle.net): the SChannel SSL singleton (0x143BF6D78), asserted to exist. Same shape as the
// RPC system's getter 0x1417F8900.
#include "D2Assert.h"

struct SChannelSsl;

extern SChannelSsl* g_0000000143BF6D78;   // 0x0000000143BF6D78

// 0x000000014180F5E0
SChannelSsl* sub_000000014180F5E0()
{
#line 72 "package_cache\\bgs-sdk\\6.3.1\\src\\low\\ssl\\ssl_impl\\schannel\\schannel.cpp"
    D2_ASSERT(g_0000000143BF6D78);
    return g_0000000143BF6D78;
}
