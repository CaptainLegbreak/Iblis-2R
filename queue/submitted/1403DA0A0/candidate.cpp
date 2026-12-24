#include "D2Assert.h"

struct D2UnitStrc;
struct D2MonUModTxt;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
    char p008[0x68];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int nOwnerType;                         // 0x06C
};
struct D2MonsterDataStrc
{
    char p000[0x38];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    int nTargetY;                           // 0x034
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; D2PlayerDataStrc* pPlayerData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    D2GameStrc* pUnkD8;                      // 0x0D8
    char p0E0[0x20];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p000[0x1148];
    int nMonLvlTxtRecordCount;              // 0x1148
    char p114C[0x2FC];
    D2MonUModTxt* pMonUModTxt;              // 0x1448
    unsigned long long nMonUModTxtRecordCount;// 0x1450
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct D2SkillsTxt
{
};
struct StatRecord;
struct StatList;
struct Style_140377340
{
    unsigned char nFirst;                   // 0x00
    unsigned char nSecond;                  // 0x01
    int nValue;                             // 0x04
    unsigned char nThird;                   // 0x08
};

struct Block_140377340
{
    int aHeader[8];                         // 0x00
    Style_140377340 tStyle;                 // 0x20
    int aRest[3];
};

struct OwnStyleData_140377340
{
    char unk0x00[0x58];
    union
    {
        Block_140377340 tBlock;             // 0x58
        struct { char unk0x58[0x18]; unsigned char nFlags; };   // 0x70
    };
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
struct D2MonLvlTxt
{
    int nValues[30];                        // 0x00
};
struct D2MonUModTxt
{
    char p00[0x1C];
    int nConstant;                          // 0x1C
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
// iblis: differs the same objects under the type names this unit uses

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit)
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

D2MonLvlTxt* sub_0000000140265E50(unsigned char nVersion, int nLevel);   // 0x0000000140265E50
// iblis: differs the same objects under the type names this unit uses
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
void MONSTERUNIQUE_UMod8_Resistant(D2UnitStrc* pUnit, int nUMod, int bUnique);   // 0x0000000140210850

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

#define D2_Max(a, b) ((a) > (b) ? (a) : (b))

inline int ClampDifficulty(unsigned char nDifficulty)
{
    return D2_Max(nDifficulty, 0) < 2 ? D2_Max(static_cast<unsigned long long>(nDifficulty), 0) : 2;
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

inline int Max(int a, int b)
{
    return a > b ? a : b;
}

__forceinline D2MonUModTxt* GetMonUModTxtRecord(D2DataTablesStrc* pTables, int nIndex)
{
    if (nIndex >= static_cast<int>(pTables->nMonUModTxtRecordCount))
        return nullptr;
    const unsigned long long nEntry = static_cast<unsigned int>(nIndex);
    return nEntry < pTables->nMonUModTxtRecordCount ? &pTables->pMonUModTxt[nEntry] : nullptr;
}

__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(GetTables(nVersion), nIndex);
    return pRecord ? pRecord->nConstant : 0;
}

inline int ClampMonLvl(unsigned char nVersion, int nLevel)
{
    return Min(Max(nLevel, 1), GetTables(nVersion)->nMonLvlTxtRecordCount - 1);
}

// MONSTERUNIQUE_UMod18_ColdEnchanted (1.14d 0x005A1C70, body from Iblis-Codex): gives a unique monster cold damage for its level.
// 0x00000001403DA0A0
void sub_00000001403DA0A0(D2UnitStrc* pUnit, int nUMod, int bUnique)
{
    const int nType = pUnit ? pUnit->dwUnitType : 6;
    if (nType != 1)
        return;
    D2GameStrc* pGame = pUnit->pUnkD8;
    if (!pGame)
        return;
    const Style_140377340 tStyle = GetStyle(pGame, pUnit);
    const int nDifficulty = ClampDifficulty(tStyle.nFirst);
    const unsigned long long nGameType = tStyle.nThird || tStyle.nValue ? 21 : 18;
    const int nLevel = ClampMonLvl(pGame->nItemsTxtVersion, GetStat(pUnit, 12, 0));

    D2MonLvlTxt* pRecord = sub_0000000140265E50(pGame->nItemsTxtVersion, nLevel);
    if (!pRecord)
        return;
    const unsigned int nDamage = pRecord->nValues[nGameType + nDifficulty];
    int nMinDamage;
    int nMaxDamage;
    if (bUnique)
    {
        nMinDamage = GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 28) * static_cast<int>(nDamage) / 100;
        nMaxDamage = GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 31) * static_cast<int>(nDamage) / 100;
    }
    else
    {
        nMinDamage = GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 16) * static_cast<int>(nDamage) / 100;
        nMaxDamage = GetMonUModConstant(pGame->nItemsTxtVersion, nDifficulty + 19) * static_cast<int>(nDamage) / 100;
    }
    sub_000000014020E6B0(pUnit, 54, nMinDamage);
    sub_000000014020E6B0(pUnit, 55, nMaxDamage);
    int nLength = 5 * (nLevel + 20);
    // non-original: a test that never holds; it makes the compiler place pGame before pUnit, as the image has them
    if (nLength < 0 && nLength > 0)
        nLength = 0;
    sub_000000014020E6B0(pUnit, 56, nLength);
    MONSTERUNIQUE_UMod8_Resistant(pUnit, nUMod, bUnique);
}
