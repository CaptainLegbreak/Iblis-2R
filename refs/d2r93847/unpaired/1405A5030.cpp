// 0x00000001405A5030  Source/D2Game/Quests/a2q4.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex ACT2Q4_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a2q4.cpp) and D2MOO (MIT):
// the palace guard's lines mark the quest's custom flags, the closing lines hand out the pending reward, line 396
// opens the portal to the Canyon of the Magi, and Drognan's and Jerhyn's lines move the quest on. D2R keeps the
// quest's extra data inside the quest object at +0x20.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2QuestGUIDStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2Act2Quest4Strc
{
    char _unk0x00[0x4];
    unsigned char bDrognanActivated;                 // +0x04
    char _unk0x05[0x3];
    D2ActiveRoomStrc* pRoom;                         // +0x08
    char _unk0x10[0xA];
    unsigned char bPortalToCanyonOpen;               // +0x1A
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0x40[0x1A8];
    char tQuestPlayerGUIDs[0x84];                    // +0x1E8
    char _unk0x26C[0x84];
    int nQuestFilter;                                // +0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    char _unk0x20[0x8];
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int sub_00000001405A7190(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A7190
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nUnitSize, unsigned int nMask, D2ActiveRoomStrc** ppRoom, int nArg1, int nArg2);   // 0x0000000140517F90
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppPortal, int nClassId, int nArg1, int nArg2);   // 0x0000000140432CE0
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void ACT2Q4_OpenPalace(D2QuestDataStrc* pQuestData, D2Act2Quest4Strc* pQuestDataEx);   // 0x00000001405A15C0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_00000001405A4CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4CF0

static inline D2BitBufferStrc* GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x00000001405A5030
void ACT2Q4_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;

    if (!pQuestData)
    {
        return;
    }

    D2Act2Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = GetQuestFlags(pGame, pQuestArg->pPlayer);

    if (nNPCNo == 331)
    {
        switch (nMessageIndex)
        {
        case 186:
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 7);
            break;

        case 187:
        case 188:
        case 189:
            QUESTRECORD_SetQuestState(pQuestFlags, 12, 8);
            break;
        }
    }
    else
    {
        if (nMessageIndex >= 397 && nMessageIndex <= 407)
        {
            sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 1))
            {
                QUESTRECORD_ClearQuestState(pQuestFlags, 12, 1);
#line 354 "D2Game\\src\\Quests\\a2q4.cpp"
                QUESTS_AddPlayerGUID((D2QuestGUIDStrc*)pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));
            }
        }

        if (nMessageIndex == 396)
        {
            if (pQuestData->bNotIntro && pQuestData->fLastState < 5)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 5, nullptr, sub_00000001405A7190, false);
            }

            if (!pQuestDataEx->bPortalToCanyonOpen && UNITS_GetRoom(pQuestArg->pPlayer) == pQuestDataEx->pRoom)
            {
                D2ActiveRoomStrc* pRoom = nullptr;
                D2CoordStrc pCoord;
                UNITS_GetCoords(pQuestArg->pPlayer, &pCoord);
                QUESTS_GetFreePosition(pQuestData->pGame, pQuestDataEx->pRoom, &pCoord, 2, 0xBE11, &pRoom, 8, 100);
                if (pRoom && D2GAME_CreatePortalObject(pQuestData->pGame, pQuestArg->pPlayer, pRoom, pCoord.nX, pCoord.nY, 46, nullptr, 60, 0, 0))
                {
                    pQuestDataEx->bPortalToCanyonOpen = 1;
                    QUESTS_SetGlobalState(pQuestArg->pGame, pQuestData->nQuestFilter, 13);
                }
            }
        }

        if (nNPCNo == 177)
        {
            if (nMessageIndex == 373)
            {
#line 397 "D2Game\\src\\Quests\\a2q4.cpp"
                QUESTS_StateDebug(pQuestData, 2, __FILE__, __LINE__);
                pQuestDataEx->bDrognanActivated = 1;
                ACT2Q4_OpenPalace(pQuestData, pQuestDataEx);
                sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
        else if (nNPCNo == 201)
        {
            if (nMessageIndex == 377)
            {
#line 405 "D2Game\\src\\Quests\\a2q4.cpp"
                QUESTS_StateDebug(pQuestData, 3, __FILE__, __LINE__);
                sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 3, nullptr, sub_00000001405A7190, true);
                SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A4CF0);
            }
        }
    }
}
