struct Game_1402EFE90
{
    char aUnk000[0x170];
    int nGameFrame;                 // 0x170
};

struct Client_1402EFE90
{
    char aUnk000[0x2B0];
    Game_1402EFE90* pGame;          // 0x2B0
    char aUnk2E8[0x4DC - 0x2B8];
    int nNextFrame;                 // 0x4DC
};

struct PlayerData_1402EFE90
{
    char aUnk00[0xF0];
    Client_1402EFE90* pClient;      // 0xF0
};

struct Unit_1402EFE90
{
    int nUnitType;                  // 0x00
    int nClassId;                   // 0x04
    int nUnitId;                    // 0x08
    char aUnk0C[0x4];
    PlayerData_1402EFE90* pPlayerData;  // 0x10
};

void sub_000000014030F400(Client_1402EFE90* pClient, short n2, unsigned char nUnitType, int nUnitId, short n5, short n6, int n7, int n8);   // 0x000000014030F400
// iblis: differs the same parameters, under the types this unit uses

// Sends the player's client a throttled update, at most once every 15 frames.
// The second argument is read from the same register as the fifth; it may be one the link step dropped.
// 0x00000001402EFE90
void sub_00000001402EFE90(Unit_1402EFE90* pUnit, short n2, short n3)
{
    if (pUnit && pUnit->nUnitType == 0)
    {
        Client_1402EFE90* pClient = pUnit->pPlayerData->pClient;
        if (pClient)
        {
            int nFrame = pClient->pGame->nGameFrame;
            if (nFrame >= pClient->nNextFrame)
            {
                pClient->nNextFrame = nFrame + 15;
                sub_000000014030F400(pClient, n2, static_cast<unsigned char>(pUnit->nUnitType), pUnit->nUnitId, n2, n3, 0, 0);
            }
        }
    }
}
