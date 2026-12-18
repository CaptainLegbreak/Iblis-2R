// 0x00000001405A0C90  Source/D2Game/Quests/a2q3.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction24_TaintedSunAltar (1.14d, Source/D2Game/Quests/a2q3.cpp) and
// D2MOO (MIT): smashing the altar of the Tainted Sun drops the viper amulets and gold, and in a quest game ends
// the darkness and completes the quest for the party. D2R's version takes only pOp: the operate table's second
// argument (nOperate) is not declared, which is what lets the act index of the vector check take rdx's home slot.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;
struct D2ActiveRoomStrc;
struct D2ItemDropStrc;
struct D2BitBufferStrc;
struct D2DrlgActStrc;
struct D2QuestDataStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;

bool D2_ReportSizeComparison(D2DetailedAssertSite*, const Size*, const Size*); // 0x0000000140075BF0

struct D2ActVector
{
    D2DrlgActStrc** pData;
    Size nSize;
    Size nCapacity;

    __forceinline D2DrlgActStrc*& get(Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }
};

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x89];
    D2ActVector tActs;                               // +0x190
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
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2Act2Quest2Strc
{
    char _unk0x00[0x24];
    int nAmulets;                                    // +0x24
};

struct D2Act2Quest3Strc
{
    char _unk0x00[0x2];
    unsigned char bDarknessApplied;                  // +0x02
    char _unk0x03[0x1];
    unsigned char bAltarDestroyed;                   // +0x04
    unsigned char bAltarInitialized;                 // +0x05
    char _unk0x06[0x2];
    int nAltarMode;                                  // +0x08
    int nAltarGUID;                                  // +0x0C
    D2ActiveRoomStrc* pRoom;                         // +0x10
    char _unk0x18[0x84];
    int nAltarLevelId;                               // +0x9C
    int nViperAmuletDropCount;                       // +0xA0
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    union
    {
        D2Act2Quest2Strc tAct2Quest2;                // +0x20
        D2Act2Quest3Strc tAct2Quest3;                // +0x20
    };
    char _unk0xC8[0x228];
    int nQuestFilter;                                // +0x2F0
};

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
typedef int (*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nItemType, int bIgnoreRarity);   // 0x000000014043FBF0
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0
void sub_00000001405930B0(D2ObjOperateFnStrc* pOp, int nQuality);   // 0x00000001405930B0
D2SeedStrc* sub_0000000140518270(D2GameStrc* pGame);   // 0x0000000140518270
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void sub_0000000140436340(D2GameStrc* pGame, D2UnitStrc* pTarget, int nTreasure, int nArg);   // 0x0000000140436340
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
void sub_0000000140351C20(unsigned char nDataSet, D2DrlgActStrc* pAct);   // 0x0000000140351C20
void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
int sub_00000001405A6FA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A6FA0
int sub_00000001405A3EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A3EB0
int sub_00000001405A44A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A44A0
int sub_00000001405A43D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A43D0
int sub_00000001405A4440(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4440
int sub_00000001405A4350(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4350
int sub_00000001405A18F0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405A18F0

static __forceinline void ACT2Q3_EndTaintedSun(D2QuestDataStrc* pQuestData, D2GameStrc* pGame)
{
    if (pGame->tActs.get(1))
    {
        pQuestData->tAct2Quest3.bDarknessApplied = 0;
        sub_0000000140351C20(pGame->nDataSet, pGame->tActs.get(1));
        SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_00000001405A3EB0);
    }
}

// 0x00000001405A0C90
int OBJECTS_OperateFunction24_TaintedSunAltar(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    D2GameStrc* pGame = pOp->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pOp->hPlayer)->pQuestData[pGame->nDifficulty];
    if ((QUESTRECORD_GetQuestState(pQuestFlags, 11, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 11, 0))
        && (QUESTRECORD_GetQuestState(pQuestFlags, 10, 0) || ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' piv') || ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' tsh')))
    {
        SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer);
        return 0;
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 10);
    D2Act2Quest3Strc* pQuestDataEx = &pQuestData->tAct2Quest3;
    UNITS_ChangeAnimMode(pOp->hObject, 1);
    pQuestDataEx->nAltarMode = 2;
    pQuestDataEx->bAltarDestroyed = 1;
    pQuestDataEx->nViperAmuletDropCount = 0;
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->hPlayer, sub_00000001405A6FA0);

    int nItemLevel = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->hObject));
    UNITS_SetDropItemCode(pOp->hObject, ' piv');
    for (int i = 0; i < pQuestDataEx->nViperAmuletDropCount; ++i)
    {
        D2UnitStrc* pItem = D2GAME_DropItemAtUnit(pOp->pGame, pOp->hObject, 7, &nItemLevel, nullptr, -1, 0);
        if (pItem)
        {
            ITEMS_SetItemFlag(pItem, 16, 1);
            D2QuestDataStrc* pQuestDataStaff = QUESTS_GetQuestData(pQuestData->pGame, 9);
            if (pQuestDataStaff)
            {
                ++pQuestDataStaff->tAct2Quest2.nAmulets;
            }
        }
    }

    sub_00000001405930B0(pOp, 4);
    const int nGoldDropCount = SEED_RollLimitedRandomNumber(sub_0000000140518270(pOp->pGame), 5) + 5;
    for (int i = 0; i < nGoldDropCount; ++i)
    {
        sub_0000000140436340(pOp->pGame, pOp->hObject, ' dlg', 2);
    }

    if (!pQuestData->bNotIntro)
    {
        return 1;
    }

            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOp->hObject);
            pQuestDataEx->pRoom = pRoom;
            pQuestDataEx->nAltarLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
            pQuestDataEx->bAltarInitialized = 1;
    #line 906 "D2Game\\src\\Quests\\a2q3.cpp"
            pQuestDataEx->nAltarGUID = UNITS_GetUnitId(pOp->hObject, __FILE__, __LINE__);
            pQuestDataEx->bAltarDestroyed = 1;

            ACT2Q3_EndTaintedSun(pQuestData, pQuestData->pGame);
    #line 910 "D2Game\\src\\Quests\\a2q3.cpp"
            QUESTS_DebugOutput(pQuestData->pGame, "Finished quest", __FILE__, __LINE__);
            QUESTS_StateDebug(pQuestData, 4, __FILE__, __LINE__ );
            QUESTS_TriggerFX(pQuestData->pGame, 6);

            if (!QUESTRECORD_GetQuestState(pQuestFlags, 11, 0))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 11, 1);
                QUESTRECORD_SetQuestState(pQuestFlags, 11, 13);
                QUESTRECORD_ClearQuestState(pQuestFlags, 11, 14);
            }

            SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->hObject, sub_00000001405A44A0);
            SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->hObject, sub_00000001405A43D0);
            SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->hObject, sub_00000001405A4440);
            QUESTS_SetGlobalState(pOp->pGame, pQuestData->nQuestFilter, 13);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A4350);
            QUESTS_CreateTimer(pQuestData, sub_00000001405A18F0, 10);

    return 1;
}
