// 0x0000000140547160  D2Game\src\Quests\a5q5.cpp  (D2R)
// Adapted from Iblis-Codex OBJECTS_OperateFunction69_InvisibleAncient (1.14d): while idle, an ancient tells a player
// who started quest 39 (Rite of Passage) but has not finished it to talk to it (message 20169).
struct D2UnitStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void sub_0000000140517E90(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pObject, int nMessage);   // 0x0000000140517E90

static __forceinline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x0000000140547160
int sub_0000000140547160(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0
        || !QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 0x27, 0)
        || QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 0x27, 4))
    {
        return 0;
    }

    sub_0000000140517E90(pOp->pGame, pOp->hPlayer, pOp->hObject, 20169);
    return 1;
}
