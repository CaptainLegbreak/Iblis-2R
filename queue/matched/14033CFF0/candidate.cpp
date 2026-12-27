// Adapted from Iblis-Codex OBJECTS_InitFunction68_CagedWussies (1.14d) and D2MOO's a5q2.cpp (MIT).
struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct D2QuestDataStrc;
struct D2RoomCoordListStrc;
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2GameStrc
{
    char p0000[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x118];
    unsigned int dwFlagEx;                  // 0x124
};
struct D2Act5Quest2Strc
{
    char p00[0x86];
    unsigned char abWaveRescued[3];      // 0x086
    char p89[0x3];
    D2CoordStrc pCagePosition[3];           // 0x08C
    int nBarbsInWaves;                      // 0x0A4
    int nRescuedWussies;                    // 0x0A8
    char pAC[0x4];
    int dwWussyGUID[3][5];                  // 0x0B0
    char pEC[0x22];
    unsigned char bCageOpened[3];           // 0x10E
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    unsigned char bNotIntro;                // 0x011
    char p012[0x1];
    unsigned char nState;                  // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x7];
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x3];
    D2Act5Quest2Strc tQuestDataEx;          // 0x020
    char p131[0x1DC];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pObject;                    // 0x08
    D2ActiveRoomStrc* pRoom;                // 0x10
    char p18[0x10];
    int nX;                                 // 0x28
    int nY;                                 // 0x2C
};
struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    D2RoomCoordListStrc* pRoomCoordList;    // 0x10
    int nMonsterId;                         // 0x18
    int nAnimMode;                          // 0x1C
    int nUnitGUID;                          // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nMaxSearchRings;                    // 0x2C
    unsigned short nFlags;                  // 0x30
    void* p38;                              // 0x38
};
typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

D2UnitStrc* D2GAME_SpawnNormalMonster(D2UnkMonCreateStrc* pArgs);   // 0x00000001403E3D80
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pData, QUESTUNITITERATE pfnCallback);   // 0x000000014032D5F0
void sub_000000014031A9D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuest);   // 0x000000014031A9D0
// iblis: differs the game goes first, not a unit; the units that call it a unit never look inside
int sub_000000014033BD60(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014033BD60

// The helpers defined inline have no call here: the link inlined them.
__forceinline void QUESTS_SetState(D2QuestDataStrc* pQuestData, int nState)
{
    char szMessage[128];
    pQuestData->fState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pQuestData->pGame), szMessage);
}
inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, int nStatus, void* pData, QUESTUNITITERATE pfnCallback, bool bActive)
{
    pQuestData->nStatusFlags = nStatus;
    pQuestData->nState = bActive;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pData, pfnCallback);
}
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
        if (pQuest->id == nQuest)
            return pQuest;
    return nullptr;
}
inline int UNITS_GetUnitId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}
inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nMode, int nRings, unsigned short nFlags)
{
    D2UnkMonCreateStrc t;
    t.p38 = nullptr;
    t.nUnitGUID = 0;
    t.nMonsterId = nMonsterId;
    t.nAnimMode = nMode;
    t.pRoom = pRoom;
    t.nMaxSearchRings = nRings;
    t.pGame = pGame;
    t.pRoomCoordList = nullptr;
    t.nFlags = nFlags;
    t.nX = nX;
    t.nY = nY;
    return D2GAME_SpawnNormalMonster(&t);
}
inline int ACT5Q2_SpawnWussies(D2QuestDataStrc* pQuestData, D2ObjInitFnStrc* pOp, int nCage)
{
    int nSpawned = 0;
    if (pQuestData && pQuestData->bNotIntro)
    {
        for (int i = 0; i < 25; ++i)
        {
            D2UnitStrc* pWussy = D2GAME_SpawnMonster(pQuestData->pGame, pOp->pRoom, pOp->nX, pOp->nY, 534, 1, 5, 0);
            if (pWussy)
            {
                pWussy->dwFlagEx |= 0x3000000;
                D2Act5Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
                pQuestDataEx->dwWussyGUID[nCage][nSpawned] = UNITS_GetUnitId(pWussy);
                ++nSpawned;
                sub_000000014031A9D0(pQuestData->pGame, pWussy, 32);
                if (nSpawned >= 5)
                    return nSpawned;
            }
        }
    }
    return nSpawned;
}

// Fills one of the three cages with five captured barbarians, once for each place a cage stands.
// 0x000000014033CFF0
void OBJECTS_InitFunction68_CagedWussies(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 32);
    D2Act5Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (!pQuestData->bNotIntro)
        return;
    if (pQuestData->fState < 2)
        QUESTS_SetState(pQuestData, 2);
    if (!pQuestData->nState && pQuestDataEx->nRescuedWussies < 5)
        QUESTS_UnitIterate(pQuestData, 0, nullptr, reinterpret_cast<QUESTUNITITERATE>(sub_000000014033BD60), true);
    for (int i = 0; i < 3; ++i)
    {
        if (!pQuestDataEx->abWaveRescued[i])
        {
            for (int j = 0; j < i; ++j)
            {
                if (pQuestDataEx->pCagePosition[j].nX == pOp->nX && pQuestDataEx->pCagePosition[j].nY == pOp->nY)
                    return;
            }
            pQuestDataEx->pCagePosition[i].nX = pOp->nX;
            pQuestDataEx->pCagePosition[i].nY = pOp->nY;
            pQuestDataEx->nBarbsInWaves += ACT5Q2_SpawnWussies(pQuestData, pOp, i);
            pQuestDataEx->abWaveRescued[i] = 1;
            pQuestDataEx->bCageOpened[i] = 0;
            break;
        }
    }
}
