// 0x0000000140484D90  Source/D2Game/Game/Clients.cpp
// Based on Iblis-Codex CLIENTS_GetClientFromClientId (1.14d 0x00537810, Source/D2Game/GAME/Clients.cpp): the game's
// client with that id, or nullptr.
#include "D2Assert.h"

struct D2ClientStrc
{
    int dwClientId;                                  // +0x00
    char _unk0x004[0x624];
    D2ClientStrc* pNext;                             // +0x628
};

struct D2GameStrc
{
    char _unk0x000[0x138];
    D2ClientStrc* pClientList;                       // +0x138
};

static inline D2ClientStrc* CLIENTS_GetClientFromClientListWithId(D2ClientStrc* pClientList, int nClientId)
{
    for (D2ClientStrc* pClient = pClientList; pClient != nullptr; pClient = pClient->pNext)
    {
        if (pClient->dwClientId == nClientId)
        {
            return pClient;
        }
    }

    return nullptr;
}

// 0x0000000140484D90
D2ClientStrc* CLIENTS_GetClientFromClientId(D2GameStrc* pGame, int nClientId)
{
#line 284 "D2Game\\src\\Game\\Clients.cpp"
    D2_ASSERT(pGame);
    return CLIENTS_GetClientFromClientListWithId(pGame->pClientList, nClientId);
}
