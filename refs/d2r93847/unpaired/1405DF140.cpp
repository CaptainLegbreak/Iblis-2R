// 0x00000001405DF140  Source/D2Game/Quests/a1q3.cpp
// After Iblis-Codex ACT1Q3_ResetMalus (Source/D2Game/QUESTS/a1q3.cpp): when the quest's countdown (+0x9C of the extra
// data) runs out with the Malus object in mode 2, the object mode is reset, the quest steps back to state 3 and cycles
// the players' status, and the Malus (object 108) returns to mode 0 (or is forgotten when gone). In D2R the quest's
// extra data sits inside the quest object at +0x20.
struct D2GameStrc;
struct D2UnitStrc;

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct D2Act1Quest3Strc
{
    char _unk0x00[0x1];
    unsigned char bMalusInitialized;                 // +0x01
    char _unk0x02[0x2];
    int nMalusGUID;                                  // +0x04
    unsigned char unused0x08;                        // +0x08
    char _unk0x09[0x8F];
    int nMalusObjectMode;                            // +0x98
    int nMalusCountdown;                             // +0x9C
};

struct D2QuestDataStrc
{
    char _unk0x00[0x8];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x1];
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xA];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest3Strc tQuestDataEx;                   // +0x20
};

void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int sub_00000001405E2CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2CA0
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0

// 0x00000001405DF140
void sub_00000001405DF140(D2QuestDataStrc* pQuestData)
{
    if (!pQuestData->bNotIntro)
    {
        return;
    }

    D2Act1Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (--pQuestDataEx->nMalusCountdown || pQuestDataEx->nMalusObjectMode != 2)
    {
        return;
    }

    pQuestDataEx->nMalusObjectMode = 0;
    if (!pQuestData->tQuestDataEx.bMalusInitialized)
    {
        return;
    }

#line 412 "D2Game\\src\\Quests\\a1q3.cpp"
    QUESTS_StateDebug(pQuestData, 3, __FILE__, __LINE__);
    pQuestData->nStatusFlags = 1;
    QUESTS_UnitIterate(pQuestData, 1, nullptr, sub_00000001405E2CA0, true);
    pQuestDataEx->unused0x08 = 0;
    if (pQuestDataEx->bMalusInitialized == 1)
    {
        D2UnitStrc* pMalus = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nMalusGUID);
#line 424 "D2Game\\src\\Quests\\a1q3.cpp"
        if (pMalus && UNITS_GetUnitClassId(pMalus, __FILE__, __LINE__) == 0x6C)
        {
            UNITS_ChangeAnimMode(pMalus, 0);
            return;
        }

        pQuestDataEx->bMalusInitialized = 0;
    }
}
