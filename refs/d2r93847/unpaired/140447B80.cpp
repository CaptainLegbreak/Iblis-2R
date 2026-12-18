// 0x0000000140447B80  Source/D2Game/Monster/MonsterMode.cpp
// D2R monster death drop (D2MOO, MIT, for the classic part: the quest treasure class of MONSTERMODE's drop): picks
// the monster's treasure class for the unit's level settings, swaps in the quest treasure class while the killer
// (or the player a killing pet belongs to) has not finished the monster's quest, and drops from it.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2StatListStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2MonStatsTxt
{
    char _unk0x00[0xC0];
    unsigned short wTreasureClass[3][8];             // +0xC0
    unsigned char nTCQuestId;                        // +0xF0
    unsigned char nTCQuestCP;                        // +0xF1
};

struct D2UnitLevelSettingsStrc
{
    unsigned char nDifficulty = 0;                   // +0x00
    unsigned char nDataSet = 0;                      // +0x01
    int nField04 = 0;                                // +0x04
    unsigned char nField08 = 0;                      // +0x08
};

struct sub_0000000140446E80_Params
{
    char _unk0x00[0x8];
    D2UnitStrc* pUnit;                               // +0x08
    void* pArg;                                      // +0x10
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
unsigned char sub_0000000143E2B5C8_Unknown(unsigned char nDataSet, int nLevelId);
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId);   // 0x00000001400976E0
D2UnitLevelSettingsStrc sub_000000014048FF40(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FF40
int sub_000000014043E8A0(D2UnitStrc* pUnit, int nLevelId);   // 0x000000014043E8A0
bool sub_00000001403AF200(D2UnitStrc* pUnit);   // 0x00000001403AF200
unsigned short sub_0000000143E2B45A_Unknown(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDifficulty, bool bTerrorized);
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int sub_0000000140335DF0(D2UnitStrc* pUnit);   // 0x0000000140335DF0
D2StatListStrc* sub_00000001402F5810(D2UnitStrc* pUnit, int nFlag);   // 0x00000001402F5810
int sub_00000001402F6E30(D2StatListStrc* pStatList);   // 0x00000001402F6E30
int sub_00000001402F6E20(D2StatListStrc* pStatList);   // 0x00000001402F6E20
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void* sub_0000000140441300(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pKiller, unsigned short nTreasureClass, int nArg5, int nLevel, int nMode, void* pArg8, void* pArg9, int nArg10);   // 0x0000000140441300

static __forceinline D2UnitStrc* MONSTERMODE_GetSummoner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = AIGENERAL_GetAiOwner(pUnit);
    if (sub_0000000140335DF0(pUnit))
    {
        D2StatListStrc* pStatList = sub_00000001402F5810(pUnit, 0x800);
        if (pStatList)
        {
            const int nOwnerType = sub_00000001402F6E30(pStatList);
            const int nOwnerGUID = sub_00000001402F6E20(pStatList);
            pOwner = SUNIT_GetServerUnit(pGame, nOwnerType, nOwnerGUID);
        }
    }

    return pOwner;
}

static __forceinline D2UnitStrc* MONSTERMODE_GetKillerPlayer(D2GameStrc* pGame, D2UnitStrc* pKiller)
{
    if (UNITS_GetUnitType(pKiller) != 0)
    {
        D2UnitStrc* pOwner = MONSTERMODE_GetSummoner(pGame, pKiller);
        if (pOwner)
        {
            pKiller = pOwner;
        }
    }

    return pKiller;
}

// 0x0000000140447B80
void* sub_0000000140447B80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, sub_0000000140446E80_Params* pParams)
{
#line 468 "D2Game\\src\\Monster\\MonsterMode.cpp"
    D2_ASSERT(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
#line 470 "D2Game\\src\\Monster\\MonsterMode.cpp"
    D2_ASSERT(pRoom);
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    sub_0000000143E2B5C8_Unknown(pGame->nDataSet, nLevelId);
#line 473 "D2Game\\src\\Monster\\MonsterMode.cpp"
    const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(pGame->nDataSet, static_cast<short>(UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__)));
#line 474 "D2Game\\src\\Monster\\MonsterMode.cpp"
    D2_ASSERT(pMonStatsTxtRecord);
    D2UnitLevelSettingsStrc tSettings;
    tSettings = sub_000000014048FF40(pGame, pUnit);
    const int nDifficulty = tSettings.nDifficulty;
    const int nLevel = sub_000000014043E8A0(pUnit, nLevelId);
    unsigned short nTreasureClass = sub_0000000143E2B45A_Unknown(pGame, pUnit, nDifficulty, sub_00000001403AF200(pUnit));
    if (pMonStatsTxtRecord->nTCQuestId > 0 && pMonStatsTxtRecord->wTreasureClass[nDifficulty][3] > 0 && pParams)
    {
        D2UnitStrc* pKiller = static_cast<D2UnitStrc*>(pParams->pArg);
        if (pKiller)
        {
            pKiller = MONSTERMODE_GetKillerPlayer(pGame, pKiller);
            if (UNITS_GetUnitType(pKiller) == 0)
            {
                D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pKiller)->pQuestData[pGame->nDifficulty];
                if (pQuestFlags
                    && QUESTRECORD_GetQuestState(pQuestFlags, pMonStatsTxtRecord->nTCQuestId, 15) != 1
                    && QUESTRECORD_GetQuestState(pQuestFlags, pMonStatsTxtRecord->nTCQuestId, 1) != 1
                    && QUESTRECORD_GetQuestState(pQuestFlags, pMonStatsTxtRecord->nTCQuestId, 0) != 1
                    && QUESTRECORD_GetQuestState(pQuestFlags, pMonStatsTxtRecord->nTCQuestId, pMonStatsTxtRecord->nTCQuestCP) != 1)
                {
                    nTreasureClass = pMonStatsTxtRecord->wTreasureClass[nDifficulty][3];
                }
            }
        }
    }

    return sub_0000000140441300(pGame, pUnit, static_cast<D2UnitStrc*>(pParams->pArg), nTreasureClass, 0, nLevel, nMode, nullptr, nullptr, 0);
}
