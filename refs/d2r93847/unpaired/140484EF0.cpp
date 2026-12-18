// 0x0000000140484EF0  D2Game\src\Game\Clients.cpp
// From Iblis-Codex's CLIENTS_GetClientId (Source/D2Game/GAME/Clients.cpp), with D2R's assert.
#include "D2Assert.h"

struct D2ClientStrc
{
    int dwClientId;
};

// 0x0000000140484EF0
int CLIENTS_GetClientId(D2ClientStrc* pClient)
{
#line 2060 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pClient);
    return pClient->dwClientId;
}
