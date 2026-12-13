struct Game_14033AAC0
{
    char aUnk000[0x170];
    int nGameFrame;                 // 0x170
};

struct Client_14033AAC0
{
    char aUnk000[0x2E0];
    Game_14033AAC0* pGame;          // 0x2E0
    char aUnk2E8[0x50C - 0x2E8];
    int nNextFrame;                 // 0x50C
};

struct PlayerData_14033AAC0
{
    char aUnk00[0xF0];
    Client_14033AAC0* pClient;      // 0xF0
};

struct Unit_14033AAC0
{
    int nUnitType;                  // 0x00
    int nClassId;                   // 0x04
    int nUnitId;                    // 0x08
    char aUnk0C[0x4];
    PlayerData_14033AAC0* pPlayerData;  // 0x10
};

void sub_000000014035A650(Client_14033AAC0* pClient, short n2, unsigned char nUnitType, int nUnitId, short n5, short n6, int n7, int n8);   // 0x000000014035A650

// Sends the player's client a throttled update, at most once every 15 frames.
// The second argument is read from the same register as the fifth; it may be one the link step dropped.
// 0x000000014033AAC0
void sub_000000014033AAC0(Unit_14033AAC0* pUnit, short n2, short n3)
{
    if (pUnit && pUnit->nUnitType == 0)
    {
        Client_14033AAC0* pClient = pUnit->pPlayerData->pClient;
        if (pClient)
        {
            int nFrame = pClient->pGame->nGameFrame;
            if (nFrame >= pClient->nNextFrame)
            {
                pClient->nNextFrame = nFrame + 15;
                sub_000000014035A650(pClient, n2, static_cast<unsigned char>(pUnit->nUnitType), pUnit->nUnitId, n2, n3, 0, 0);
            }
        }
    }
}
