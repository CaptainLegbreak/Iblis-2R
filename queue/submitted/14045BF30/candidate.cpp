#include "D2Assert.h"

struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SkillsTxt
{
    char p00[0x70];
    int dwAuraFilter;                       // 0x70
    short wAuraStat[6];                     // 0x74
    unsigned int dwAuraLenCalc;             // 0x80
    unsigned int dwAuraRangeCalc;           // 0x84
    unsigned int dwAuraStatCalc[6];         // 0x88
    char pA0[2];
    short wAuraTargetState;                 // 0xA2
    short wAuraEvent[4];                    // 0xA4
    short wAuraEventFunc[4];                // 0xAC
    char pB4[0xDC];
    unsigned int dwCalc[4];                 // 0x190
};
struct D2DifficultyLevelsTxt
{
    char p00[0x18];
    int dwAiCurseDivisor;                   // 0x18
    char p1C[0x68];
};
struct D2DataTables
{
    char p00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
    char p2D4[0xFC4];
    int nItemStatCostTxtRecordCount;        // 0x1298
    char p129C[0x27C];
    D2DifficultyLevelsTxt* pDifficultyLevelsTxt; // 0x1518
    int nDifficultyLevelsTxtRecordCount;    // 0x1520
};
struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;              // 0x00
    void* pUnused;                          // 0x08
};
struct D2UnitStrc;
struct AiControl_14045B670
{
    char p00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct MonsterData_14045B670
{
    char p00[0x38];
    AiControl_14045B670* pAiControl;        // 0x38
};
struct D2DynamicPathStrc
{
    char p00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    MonsterData_14045B670* pMonsterData;    // 0x010
    char p18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p40[0xA8];
    int ownerType;                          // 0x0E8
    int ownerId;                            // 0x0EC
    char pF0[0x34];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
};
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
const D2SkillsTxt* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
// iblis: differs the same object under the type this unit uses
Style_140377340 sub_0000000140377340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140377340
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type this unit uses

__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline void UNITS_SetFlag40(D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
}
struct D2CurseArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    int bResetAi;                           // 0x10
    int bUpdateAnimRate;                    // 0x14
    int nSkillId;                           // 0x18
    int nSkillLevel;                        // 0x1C
    int nOwnerGuid;                         // 0x20
    int nDuration;                          // 0x24
    int nAuraStat[6];                       // 0x28
    int nAuraStatCalc[6];                   // 0x40
    int nAuraTargetState;                   // 0x58
    int nCalcValue;                         // 0x5C
    short nAuraEvent[4];                    // 0x60
    short nAuraEventFunc[4];                // 0x68
};
struct D2ItemStatCostTxt
{
    char p00[5];
    unsigned char nFlags;                   // 0x05
};
typedef int (*CURSECALLBACK)(D2UnitStrc* pUnit, void* pArg);
D2ItemStatCostTxt* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
// iblis: differs the same object under the type this unit uses
unsigned int sub_000000014029D7D0(unsigned char nVersion, int nState);   // 0x000000014029D7D0
int sub_000000014045AE70(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014045AE70
int sub_00000001403ADA40(D2GameStrc* pGame, int nTargetType, D2UnitStrc* pUnit, int nRange, CURSECALLBACK pfCallback, void* pArg);   // 0x00000001403ADA40
int sub_000000014045BA10(D2UnitStrc* pUnit, void* pArg);   // 0x000000014045BA10

inline int GetOwnerGuid(D2UnitStrc* pUnit)
{
    int nGuid = -1;
    if (pUnit)
        nGuid = pUnit->dwOwnerGUID;
    return nGuid;
}

// Casts a curse on the units around the target, with the skill's first calculation passed on in the call.
// 0x000000014045BF30
int sub_000000014045BF30(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;
    if (pSkillsTxtRecord->wAuraStat[0] < -1
        || pSkillsTxtRecord->wAuraStat[0] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount
        || pSkillsTxtRecord->wAuraTargetState < 0
        || pSkillsTxtRecord->wAuraTargetState >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nStatesTxtRecordCount)
        return 0;
    UNITS_SetFlag40(pUnit);
    const int nRange = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    int nLength = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, nSkillId, nSkillLevel);
    const int nState = pSkillsTxtRecord->wAuraTargetState;
    if (sub_000000014029D7D0(pGame->nItemsTxtVersion, nState))
        nLength = sub_000000014045AE70(pGame->nItemsTxtVersion, sub_0000000140377340(pGame, pUnit).nFirst, nLength);
    D2CurseArgStrc tArgs = {};
    tArgs.pGame = pGame;
    tArgs.pUnit = pUnit;
    tArgs.nSkillId = nSkillId;
    tArgs.nSkillLevel = nSkillLevel;
    tArgs.nOwnerGuid = GetOwnerGuid(pUnit);
    tArgs.nDuration = nLength;
    tArgs.bUpdateAnimRate = 0;
    for (int i = 0; i < 6; ++i)
    {
        tArgs.nAuraStat[i] = -1;
        if (pSkillsTxtRecord->wAuraStat[i] < 0 || pSkillsTxtRecord->wAuraStat[i] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nItemStatCostTxtRecordCount)
            break;
        const D2ItemStatCostTxt* pStat = sub_00000001400F94C0(pGame->nItemsTxtVersion, pSkillsTxtRecord->wAuraStat[i]);
        if (!pStat)
            break;
        if (pStat->nFlags & 1)
            tArgs.bUpdateAnimRate = 1;
        tArgs.nAuraStat[i] = pSkillsTxtRecord->wAuraStat[i];
        tArgs.nAuraStatCalc[i] = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraStatCalc[i], nSkillId, nSkillLevel);
    }
    tArgs.nAuraTargetState = nState;
    tArgs.nCalcValue = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    return sub_00000001403ADA40(pGame, pSkillsTxtRecord->dwAuraFilter, pUnit, nRange, sub_000000014045BA10, &tArgs);
}
