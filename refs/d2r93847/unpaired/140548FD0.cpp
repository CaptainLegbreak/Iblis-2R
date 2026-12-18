// 0x0000000140548FD0  Source/D2Game/Quests/a5q3.cpp
// Based on Iblis-Codex OBJECTS_InitFunction69_NihlathakStartOutsideTown (Source/D2Game/QUESTS/a5q3.cpp): once
// Nihlathak has left town, spawns him (his super unique, read from the data tables at +0x1110) at the object and
// records him in the quest. In D2R the quest's extra data sits inside the quest object at +0x20.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2ObjInitFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pObject;                             // +0x08
    D2ActiveRoomStrc* pRoom;                         // +0x10
    char _unk0x18[0x10];
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
};

struct D2DataTablesStrc
{
    char _unk0x0000[0x1110];
    unsigned short wNihlathakSuperUnique;            // +0x1110
};

struct D2Act5Quest3Strc
{
    char _unk0x00[0x88];
    int bNihlathakLeftTown;                          // +0x88
    char _unk0x8C[0x6];
    unsigned char bNilathakOutsideTownSpawned;       // +0x92
    char _unk0x93[0xD];
    int nNihlathakOutsideTownGUID;                   // +0xA0
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act5Quest3Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
int DATATBLS_MapSuperUniqueId(unsigned char nDataSet, int nType, int nSuperUnique);   // 0x0000000140396EA0
D2UnitStrc* D2GAME_SpawnPresetMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nClassId, int nX, int nY, int nMode, short nFlags);   // 0x000000014050A050
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x000000014034A330

// 0x0000000140548FD0
void OBJECTS_InitFunction69_NihlathakStartOutsideTown(D2ObjInitFnStrc* pOp)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 33);
    if (!pQuestData)
    {
        return;
    }

    D2Act5Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestDataEx->bNihlathakLeftTown != 1 || pQuestDataEx->bNilathakOutsideTownSpawned)
    {
        return;
    }

    const int nMonsterId = DATATBLS_MapSuperUniqueId(pOp->pGame->nDataSet, 2, DATATBLS_GetDataTables(pOp->pGame->nDataSet)->wNihlathakSuperUnique);
    D2UnitStrc* pNihlathak = D2GAME_SpawnPresetMonster(pOp->pGame, pOp->pRoom, nMonsterId, pOp->nX, pOp->nY, 1, 0);
    if (pNihlathak)
    {
#line 1536 "D2Game\\src\\Quests\\a5q3.cpp"
        pQuestDataEx->nNihlathakOutsideTownGUID = UNITS_GetUnitId(pNihlathak, __FILE__, __LINE__);
        pQuestDataEx->bNilathakOutsideTownSpawned = 1;
    }
}
