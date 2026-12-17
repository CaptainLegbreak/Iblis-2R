// iblis: std:c++17
// ACT5Q2_SpawnRescuePortal: opens the rescue portal by a freed barbarian group and updates the quest state.
// Body from Iblis-Codex's ACT5Q2_SpawnRescuePortal (1.14d 0x005888D0, Source/D2Game/QUESTS/a5q2.cpp); D2R keeps the
// quest's own data inside D2QuestDataStrc (+0x20) and reads units through accessors.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x6B];
    int dwGameFrame;                                 // +0x170
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2Act5Quest2Strc
{
    char tPlayerGUIDs[0x84];                         // +0x00
    unsigned char bQualKehkActivated;                // +0x84
    unsigned char unused0x85;                        // +0x85
    unsigned char bWussiesSpawned[3];                // +0x86
    unsigned char pad0x89;                           // +0x89
    unsigned short pad0x8A;                          // +0x8A
    D2CoordStrc pWussieCoords[3];                    // +0x8C
    int nSpawnedWussies;                             // +0xA4
    int nKilledWussies;                              // +0xA8
    int nFreedWussies;                               // +0xAC
    int nWussieGUIDs[3][5];                          // +0xB0
    int nPortalGUIDs[3];                             // +0xEC
    unsigned char bPortalSpawned[3];                 // +0xF8
    unsigned char pad0xFB;                           // +0xFB
    int nPortalUpdateInvocations[3];                 // +0xFC
    unsigned char bGroupDone[3];                     // +0x108
    unsigned char bChangeToSpecialObjectMode[3];     // +0x10B
    unsigned char bPortalAttempted[3];               // +0x10E
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0xC];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest2Strc tAct5Quest2;                    // +0x20
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

using QUESTUNITITERATE = int (*)(D2GameStrc*, D2UnitStrc*, void*);

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
int sub_000000014054A6A0(D2QuestDataStrc* pQuestData, D2UnitStrc* pUnit);   // 0x000000014054A6A0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void DUNGEON_GetAdjacentRoomsListFromRoom(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRoomList, int* pNumRooms);   // 0x00000001402EFDE0
D2UnitStrc* sub_00000001402EFD90_GetFirstUnit(D2ActiveRoomStrc* pRoom);    // 0x00000001402EFD90
D2UnitStrc* sub_000000014034B4A0_GetRoomNext(D2UnitStrc* pUnit);           // 0x000000014034B4A0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* sub_0000000140490410(int nUnitType, int nClassId, int nX, int nY, D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, unsigned short nFlags, int nKind, int nArg8, void* pArg9);   // 0x0000000140490410
// iblis: differs the verified callers (0x1405A5490 and others) return the new unit and pass the room
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, unsigned int fCollision, D2ActiveRoomStrc** ppRoom, int nId, int nRadius);   // 0x0000000140517F90
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void DUNGEON_ToggleHasPortalFlag(D2ActiveRoomStrc* pRoom, int bReset);   // 0x00000001402F0530
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, int nStatus, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bSend);   // 0x0000000140517B40
int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestRecord, int nQuestId, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestRecord, int nQuestId, int nState);   // 0x0000000140325C00
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int sub_0000000140550740(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x0000000140550740
int sub_000000014054C740(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014054C740
int sub_000000014054C6A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014054C6A0
int sub_000000014054C7B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x000000014054C7B0

// 0x0000000140549280
void ACT5Q2_SpawnRescuePortal(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 32);
    if (!pQuestData)
        return;
    else
    {

        D2Act5Quest2Strc* pQuestDataEx = &pQuestData->tAct5Quest2;
        const int nIndex = sub_000000014054A6A0(pQuestData, pTarget);
        if (nIndex < 0 || pQuestDataEx->bPortalAttempted[nIndex] == 1)
            return;
    
        D2CoordStrc tCoords;
        tCoords.nX = pQuestDataEx->pWussieCoords[nIndex].nX + 12;
        tCoords.nY = pQuestDataEx->pWussieCoords[nIndex].nY;
        D2ActiveRoomStrc* pTargetRoom = UNITS_GetRoom(pTarget);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        bool bFound = false;
        if (!pRoom)
            return;
    
        D2ActiveRoomStrc** ppRooms;
        int nRooms;
        DUNGEON_GetAdjacentRoomsListFromRoom(pRoom, &ppRooms, &nRooms);
        for (unsigned int i = 0; i < (unsigned int)nRooms; ++i)
        {
            D2UnitStrc* pUnit = sub_00000001402EFD90_GetFirstUnit(ppRooms[i]);
            while (pUnit)
            {
    #line 915 "D2Game\\src\\Quests\\a5q2.cpp"
                if (UNITS_GetUnitType(pUnit) == 1 && UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == 434 && UNITS_GetUnitMode(pUnit) == 12 && DRLG_UnitEdgeDistance(pUnit, pTarget) < 15)
                {
                    pTargetRoom = UNITS_GetRoom(pUnit);
                    UNITS_GetCoords(pUnit, &tCoords);
                    tCoords.nX += 2;
                    bFound = true;
                    break;
                }
    
                pUnit = sub_000000014034B4A0_GetRoomNext(pUnit);
            }
        }
    
        if (!bFound)
            return;
    
        const int nY = tCoords.nY;
        const int nX = tCoords.nX;
        pQuestDataEx->bPortalAttempted[nIndex] = 1;
        pRoom = COLLISION_GetRoomBySubTileCoordinates(pTargetRoom, nX, nY);
        D2UnitStrc* pPortal = sub_0000000140490410(2, 189, tCoords.nX, tCoords.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
        if (!pPortal)
        {
            pPortal = sub_0000000140490410(2, 189, tCoords.nX - 2, tCoords.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
            if (!pPortal && pRoom)
            {
                D2ActiveRoomStrc* pFreeRoom = pRoom;
                QUESTS_GetFreePosition(pGame, pRoom, &tCoords, 2, 0x8000, &pFreeRoom, 17, 100);
                if (pFreeRoom)
                    pPortal = sub_0000000140490410(2, 189, tCoords.nX, tCoords.nY, pQuestData->pGame, pFreeRoom, 1, 1, 0, nullptr);
                else
                    pPortal = sub_0000000140490410(2, 189, tCoords.nX, tCoords.nY, pQuestData->pGame, pRoom, 1, 1, 0, nullptr);
            }
        }
    
        if (pPortal)
        {
            pQuestDataEx->bPortalSpawned[nIndex] = 1;
    #line 961 "D2Game\\src\\Quests\\a5q2.cpp"
            pQuestDataEx->nPortalGUIDs[nIndex] = UNITS_GetUnitId(pPortal, __FILE__, __LINE__);
            EVENT_SetEvent(pQuestData->pGame, pPortal, 7, pQuestData->pGame->dwGameFrame + 25, 0, 0, 0);
            DUNGEON_ToggleHasPortalFlag(UNITS_GetRoom(pPortal), 0);
        }
    
        D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
        if (pQuestDataEx->nSpawnedWussies == pQuestDataEx->nKilledWussies + pQuestDataEx->nFreedWussies && pQuestDataEx->bWussiesSpawned[0] && pQuestDataEx->bWussiesSpawned[1] && pQuestDataEx->bWussiesSpawned[2])
        {
            if (pQuestDataEx->nFreedWussies > 11)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 3, nullptr, sub_0000000140550740, true);
                if (!QUESTRECORD_GetQuestState(pQuestFlags, 36, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 36, 1))
                {
                    QUESTRECORD_SetQuestState(pQuestFlags, 36, 13);
                    QUESTRECORD_SetQuestState(pQuestFlags, 36, 1);
                    const int nFreed = pQuestDataEx->nFreedWussies;
                    if (nFreed == 15)
                        QUESTRECORD_SetQuestState(pQuestFlags, 36, 5);
                    else if (nFreed == 14)
                        QUESTRECORD_SetQuestState(pQuestFlags, 36, 6);
                    else
                        QUESTRECORD_SetQuestState(pQuestFlags, 36, 7);
                }
    
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, sub_000000014054C740);
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, sub_000000014054C6A0);
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, sub_000000014054C7B0);
            }
            else
            {
                SUNIT_IterateUnitsOfType(pGame, 0, pPlayer, sub_000000014054C6A0);
            }
        }
        else
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 36, 4);
            if (pQuestDataEx->nKilledWussies < 5)
            {
                pQuestData->nStatusFlags = 32;
                QUESTS_UnitIterate(pQuestData, 2, nullptr, sub_0000000140550740, true);
            }
    
            pQuestDataEx->bQualKehkActivated = 0;
        }
    }
}
