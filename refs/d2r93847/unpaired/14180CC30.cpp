// 0x000000014180CC30  package_cache\bgs-sdk\6.3.1\src\low\rpc\rpc_frame_transport_debug.cpp
// bgs-sdk 6.3.1: the name of a frame-transport state (one of 4, asserted) from the table 0x142A10280.
#include "D2Assert.h"

extern const char* g_0000000142A10280[];   // 0x0000000142A10280

// 0x000000014180CC30
const char* sub_000000014180CC30(int nState)
{
#line 29 "package_cache\\bgs-sdk\\6.3.1\\src\\low\\rpc\\rpc_frame_transport_debug.cpp"
    D2_ASSERT((unsigned int)nState < 4);
    return g_0000000142A10280[nState];
}
