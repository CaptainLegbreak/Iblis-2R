#include "D2Assert.h"


extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct D2UnitStrc;
struct D2MonUModTxt;
struct UnitEvent;
struct D2SkillListStrc;
struct StatList
{
    char p000[0x1C];
    int flags;                              // 0x1C
    char p020[0x48];
    StatList* previous;              // 0x68
    char p070[0x60 - 0x40];
    StatList* last;               // 0x090
};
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
    StatList* stats;                  // 0x088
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
    int aRest[11];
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
struct Record_140265E50
{
    int nValues[30];                        // 0x00
};
struct D2MonUModTxt
{
    char p00[0x1C];
    int nConstant;                          // 0x1C
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70

// The game's difficulty, act and version, or a monster's own when its data has flag 4 set (0x140377340 in 95032).
__forceinline Style_140377340 GetStyle(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    GameStyle_140377340* pDefaults = reinterpret_cast<GameStyle_140377340*>(pGame);
            for (int nNone = 0; nNone < 0; ++nNone) {}
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        OwnStyleData_140377340* o_pData = *reinterpret_cast<OwnStyleData_140377340**>(reinterpret_cast<char*>(pUnit) + 0x10);
        OwnStyleData_140377340*& pData = o_pData;
        if (pData && (pData->nFlags & 4))
        {
            Block_140377340 tBlock = pData->tBlock;
            tStyle = tBlock.tStyle;
        }
    }
    return tStyle;
}

Record_140265E50* sub_0000000140265E50(unsigned char nVersion, int nLevel);   // 0x0000000140265E50
struct Record_1400C5F30
{
    char p00[0x25];
    unsigned char nFlags25;                 // 0x25
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nClassId);   // 0x00000001400C5F30
int STATLIST_SetStatValue(unsigned char nVersion, StatList* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E3E0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int sub_000000014020E750(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x000000014020E750

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

#define D2_Max(a, b) ((a) > (b) ? (a) : (b))

inline unsigned long long ClampDifficulty(unsigned char nDifficulty)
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
    if (static_cast<unsigned int>(nIndex) >= pTables->nMonUModTxtRecordCount)
        return nullptr;
    return &pTables->pMonUModTxt[static_cast<unsigned int>(nIndex)];
}

__forceinline int GetMonUModConstant(unsigned char nVersion, int nIndex)
{
    D2DataTablesStrc* pTables = GetTables(nVersion);
    if (nIndex >= static_cast<int>(GetTables(nVersion)->nMonUModTxtRecordCount))
        return 0;
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(pTables, nIndex);
    if (!pRecord)
        return 0;
    return pRecord->nConstant;
}

inline Record_140265E50* GetMonLvlTxtRecord(unsigned char nVersion, int nLevel)
{
    return sub_0000000140265E50(nVersion, Min(Max(nLevel, 1), GetTables(nVersion)->nMonLvlTxtRecordCount - 1));
}

inline StatList* STATLIST_GetStatListFromUnitAndFlag(D2UnitStrc* pUnit, int nFlag)
{
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (pStats->flags >= 0)
        return nullptr;
    for (StatList* pList = pStats->last; pList; pList = pList->previous)
        if (pList->flags & nFlag)
            return pList;
    return nullptr;
}
inline void STATLIST_SetStatIfListIsValid(unsigned char nVersion, StatList* pStatList, int nStatId, int nValue, unsigned short nLayer)
{
    if (pStatList)
        STATLIST_SetStatValue(nVersion, pStatList, nStatId, nValue, nLayer);
}

// The second half of MONSTERUNIQUE_ApplyElementalDamage: gives the unit the element's damage for its level (monlvl,
// with monumod rows 28 and 31 as the percentages) and adds 40 to the element's length when it has one.
__forceinline int GetDamage(unsigned char nVersion, int nIndex, int nDamage)
{
    struct W_nPercent_7 { int v; }; W_nPercent_7 w_nPercent; w_nPercent.v = GetMonUModConstant(nVersion, nIndex);
    if (!w_nPercent.v)
        return 0;
    return w_nPercent.v * nDamage / 100;
}

// 0x00000001403DADD0
void sub_00000001403DADD0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMinDamageStatId, int nMaxDamageStatId, int nLengthStatId)
{
    if (pUnit && pUnit->dwUnitType == 3)
    {
        Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(pGame->nItemsTxtVersion, pUnit->dwClassId);
        if (!pMissilesTxtRecord || (0x20 & pMissilesTxtRecord->nFlags25))
            return;
    }

    const Style_140377340 tStyle = GetStyle(pGame, pUnit);
    const unsigned long long nDifficulty = ClampDifficulty(tStyle.nFirst);
    const unsigned long long nGameType = tStyle.nThird || tStyle.nValue ? 21 : 18;
    Record_140265E50* pRecord = GetMonLvlTxtRecord(pGame->nItemsTxtVersion, GetStat(pUnit, 12, 0));
    if (!pRecord)
        return;
    const unsigned int nDamage = pRecord->nValues[nGameType + nDifficulty];
    struct W_nMinDamage_12 { int v; }; W_nMinDamage_12 w_nMinDamage; w_nMinDamage.v = GetMonUModConstant(pGame->nItemsTxtVersion, 28) * static_cast<int>(nDamage) / 100;
    const int nMaxDamage = GetMonUModConstant(pGame->nItemsTxtVersion, 31) * static_cast<int>(nDamage) / 100;

    StatList* pStatList = nullptr;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        pStatList = STATLIST_GetStatListFromUnitAndFlag(pUnit, 1);
        STATLIST_SetStatIfListIsValid(ArgCopy_E(pGame->nItemsTxtVersion), ArgCopy_E(pStatList), ArgCopy_E(nMinDamageStatId), ArgCopy_E(w_nMinDamage.v), 0);
        STATLIST_SetStatIfListIsValid(pGame->nItemsTxtVersion, pStatList, nMaxDamageStatId, nMaxDamage, 0);
    }
    else
    {
        STATLIST_SetUnitStat(pUnit, nMinDamageStatId, w_nMinDamage.v, 0);
        STATLIST_SetUnitStat(pUnit, nMaxDamageStatId, nMaxDamage, 0);
    }

    if (nLengthStatId == -1)
        return;

    const int nLength = sub_000000014020E750(pUnit, nLengthStatId, 0) + 40;
    if (pUnit && pUnit->dwUnitType == 1)
        STATLIST_SetStatIfListIsValid(pGame->nItemsTxtVersion, pStatList, nLengthStatId, nLength, 0);
    else
        STATLIST_SetUnitStat(pUnit, nLengthStatId, nLength, 0);
}
