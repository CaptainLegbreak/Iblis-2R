// 0x0000000140486450  Source/D2Game/Game/Clients.cpp
// Sets client flag 0x10 (asserting the client), next to Iblis-Codex's CLIENTS_ accessors in Clients.cpp.
#include "D2Assert.h"

struct D2ClientStrc
{
    char _unk0x000[0x4E0];
    unsigned int dwFlags;                            // +0x4E0
};

// 0x0000000140486450
void sub_0000000140486450(D2ClientStrc* pClient)
{
#line 2480 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);

    pClient->dwFlags |= 0x10;
}
