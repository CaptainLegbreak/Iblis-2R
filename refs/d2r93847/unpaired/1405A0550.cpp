// 0x00000001405A0550  Source/D2Game/Quests/a2q4.cpp
// Based on Iblis-Codex OBJECTS_InitFunction29_ArcaneSanctuaryPortal (Source/D2Game/QUESTS/a2q4.cpp): the Arcane
// Sanctuary portal (in the sanctuary or in palace cellar 3) takes the mode the quest holds for it; a portal still
// operating turns open, with an end-of-animation event after its operate frames. In D2R the quest's extra data sits
// inside the quest object at +0x20.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[2];                      // +0x98
};

struct D2Act2Quest4Strc
{
    char _unk0x00[0x46];
    unsigned short nPortalModeInSanctuary;           // +0x46
    unsigned short nPortalModeInCellar;              // +0x48
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720

// 0x00000001405A0550
void OBJECTS_InitFunction29_ArcaneSanctuaryPortal(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 11);
    if (!pQuestData)
    {
        return;
    }

    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pOp->pRoom);

    D2Act2Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;

    if (nLevelId == 74)
    {
        UNITS_ChangeAnimMode(pOp->pObject, pQuestDataEx->nPortalModeInSanctuary);
        if (pQuestDataEx->nPortalModeInSanctuary == 1)
        {
            pQuestDataEx->nPortalModeInSanctuary = 2;

#line 1374 "D2Game\\src\\Quests\\a2q4.cpp"
            const int nClassId = UNITS_GetUnitClassId(pOp->pObject, __FILE__, __LINE__);
            const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, nClassId);
            EVENT_SetEvent(pOp->pGame, pOp->pObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->dwGameFrame + 1, 0, 0, 0);
        }
    }
    else if (nLevelId == 54)
    {
        UNITS_ChangeAnimMode(pOp->pObject, pQuestDataEx->nPortalModeInCellar);
        if (pQuestDataEx->nPortalModeInCellar == 1)
        {
            pQuestDataEx->nPortalModeInCellar = 2;

#line 1385 "D2Game\\src\\Quests\\a2q4.cpp"
            const int nClassId = UNITS_GetUnitClassId(pOp->pObject, __FILE__, __LINE__);
            const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pOp->pGame->nDataSet, nClassId);
            EVENT_SetEvent(pOp->pGame, pOp->pObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->dwGameFrame + 1, 0, 0, 0);
        }
    }
}
