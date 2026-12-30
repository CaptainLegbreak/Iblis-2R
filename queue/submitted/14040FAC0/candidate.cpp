#include "D2Assert.h"
#include <cstring>

struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0x128];
    int dwOwnerGUID;                        // 0x12C
};

struct D2SkillsTxt
{
    char p000[0x74];
    short wAuraStat[6];                     // 0x074
    int dwAuraLenCalc;                      // 0x080
    int dwAuraRangeCalc;                    // 0x084
    int dwAuraStatCalc[6];                  // 0x088
    char p0A0[0x2];
    short wAuraTargetState;                 // 0x0A2
};

struct D2DataTablesStrc
{
    char p0000[0x1260];
    int nItemStats;                         // 0x1260
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Record_1400DD5D0
{
    char p00[0x5];
    unsigned char nFlags;                   // 0x05
};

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
    char unk0x5C[0x4];
    short nAuraEvent[4];                    // 0x60
    short nAuraEventFunc[4];                // 0x68
};

struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    Style_140377340 tStyle;                 // 0x00
    int aRest[11];                          // 0x0C
};

struct OwnStyleData_140377340
{
    char unk0x00[0x70];
    unsigned char nFlags;                   // 0x70
    char unk0x71[7];
    Block_140377340 tBlock;                 // 0x78
};

struct GameStyle_140377340
{
    char unk0x000[0x101];
    unsigned char nThird;                   // 0x101
    char unk0x102[2];
    unsigned char nFirst;                   // 0x104
    char unk0x105;
    unsigned char nSecond;                  // 0x106
    char unk0x107;
    int nValue;                             // 0x108
};
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x000000014028D240
int sub_000000014040F670(unsigned char nVersion, unsigned char nDifficulty, int nLength);   // 0x000000014040F670
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014040F340(D2UnitStrc* pUnit, void* pArg);   // 0x000000014040F340

inline bool GetBlock(OwnStyleData_140377340* pData, Block_140377340* pBlock)
{
    if (!pData)
        return false;
    *pBlock = pData->tBlock;
    return true;
}

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int Evaluate(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel)
{
    return sub_000000014028D240(nVersion, pUnit, nCalc, nSkill, nLevel);
}

inline unsigned int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// Puts the curse of skill 71 (dim vision) on the target, with the stats, the length and the state that the skill's record gives.
// 0x000000014040FAC0
void sub_000000014040FAC0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillLevel)
{
    D2SkillsTxt* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, 0x47);
    if (!pSkillsTxtRecord)
        return;
    const unsigned char nDifficulty = GetStyle(pGame, pUnit).nFirst;
    const int nBaseLength = Evaluate(pGame->nItemsTxtVersion, pUnit, pSkillsTxtRecord->dwAuraLenCalc, 0x47, nSkillLevel);
    const int nLength = sub_000000014040F670(pGame->nItemsTxtVersion, nDifficulty, nBaseLength);
    {
        D2CurseArgStrc tArg = {};
        tArg.pGame = pGame;
        tArg.pUnit = pUnit;
        tArg.nSkillId = 0x47;
        tArg.bResetAi = 1;
        tArg.nSkillLevel = nSkillLevel;
        tArg.nOwnerGuid = UNITS_GetOwnerGUID(pUnit);
        tArg.nDuration = nLength;
        tArg.bUpdateAnimRate = 0;
        // The record stepped on by one short a turn, so that wAuraStat[0] is the turn's stat.
        const D2SkillsTxt* pWalk = pSkillsTxtRecord;
        const int* pRecordCalc = pSkillsTxtRecord->dwAuraStatCalc + 6;
        int* pValue = tArg.nAuraStatCalc;
        for (int i = 0; i < 6; ++i, pWalk = reinterpret_cast<const D2SkillsTxt*>(reinterpret_cast<const char*>(pWalk) + sizeof(short)), ++pValue, ++pRecordCalc)
        {
            int bUpdate = tArg.bUpdateAnimRate;
            const short nStat = pWalk->wAuraStat[0];
            if (nStat < 0 || nStat >= GetTables(pGame->nItemsTxtVersion)->nItemStats)
            {
                tArg.nAuraStat[i] = -1;
                break;
            }
            Record_1400DD5D0* pStatRecord = sub_00000001400DD5D0(pGame->nItemsTxtVersion, nStat);
            if (!pStatRecord)
                break;
            if (pStatRecord->nFlags & 1)
                bUpdate = 1;
            tArg.bUpdateAnimRate = bUpdate;
            pValue[-6] = pWalk->wAuraStat[0];
            const int nLevel = nSkillLevel;
            *pValue = sub_000000014028D240(pGame->nItemsTxtVersion, pUnit, pRecordCalc[-6], 0x47, nLevel);
        }
        tArg.nAuraTargetState = pSkillsTxtRecord->wAuraTargetState;
        sub_000000014040F340(pTarget, &tArg);
    }
}
