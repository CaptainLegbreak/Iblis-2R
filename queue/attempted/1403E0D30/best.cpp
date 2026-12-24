// Applies a desecrated region to a monster as it spawns: a boss-like monster (its MonStats flag) is raised to the area's
// level plus three; any other monster gets the region's modifier when it lacks it, with the modifier's own setup.
#include "D2Assert.h"

struct D2LevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2RoomExStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2RoomExStrc* data;                     // 0x18
};
struct Region_1403E0D30
{
    char unk0x000[0x2F1];
    bool bActive;                           // 0x2F1
    char unk0x2F2[0xA90 - 0x2F2];
    unsigned char nUMod;                    // 0xA90
};
struct D2GameStrc
{
    char unk0x000[0x101];
    unsigned char n101;                     // 0x101
    char unk0x102[0x104 - 0x102];
    unsigned char nSlot;                    // 0x104
    char unk0x105;
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107;
    int n108;                               // 0x108
    char unk0x10C[0x1D0 - 0x10C];
    Region_1403E0D30* pRegions[1];          // 0x1D0
};
struct Info_1403E0D30
{
    int n00;                                // 0x00
    unsigned char nSlot;                    // 0x04
    unsigned char nVersion;                 // 0x05
    unsigned char n06;                      // 0x06
    char unk0x07;
};
struct InfoBlock_1403E0D30
{
    int n00;                                // 0x00
    Info_1403E0D30 tInfo;                   // 0x04
    int n0C;                                // 0x0C
};
struct State_1403E0D30
{
    char unk0x00[0x10];
    InfoBlock_1403E0D30 tBlock;             // 0x10
    char unk0x20[0x08];
    int nLevelDelta;                        // 0x28
    char unk0x2C[0x38 - 0x2C];
};
struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short wTypeFlags;              // 0x1A
    char unk0x1C[0x20 - 0x1C];
    unsigned char nMonUMods[9];             // 0x20
    char unk0x29[0x30 - 0x29];
    unsigned short nFlags30;                // 0x30
    char unk0x32[0x78 - 0x32];
    State_1403E0D30 tState;                 // 0x78
};
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x018[0x88 - 0x18];
    StatList* pStatList;                    // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
struct D2MonUModTxt
{
    char unk0x00[0x20];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1468];
    D2MonUModTxt* pMonUModTxt;              // 0x1468
    unsigned long long nMonUModTxtRecordCount; // 0x1470
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct D2MonStatsTxt_1400670E0
{
    char unk0x00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
};
struct StatRecord;
struct Unit;
typedef void (*UModFn_1403E0D30)(D2UnitStrc* pUnit, unsigned char nUMod, unsigned int bArg);
extern UModFn_1403E0D30 g_0000000141574260[];   // 0x0000000141574260

D2MonStatsTxt_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs returns this file's view of the MonStats row, only its +0x3C flag byte
int sub_00000001402EB4E0(D2GameStrc* pGame, int nLevelId, int nDifficulty, int bAlternate);   // 0x00000001402EB4E0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
int sub_00000001403D6A20(D2UnitStrc* pUnit, const D2MonUModTxt* pRecord, int bIgnoreLevel);   // 0x00000001403D6A20

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline D2MonsterDataStrc* GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}
__forceinline int MaxV(int a, int b) { return a < b ? b : a; }
__forceinline int ClampV(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
template <class T> inline const T& Max_1403DDAC0(const T& a, const T& b) { return a < b ? b : a; }
template <class T> inline const T& Clamp_1403DDAC0(const T& v, const T& lo, const T& hi) { return v < lo ? lo : v > hi ? hi : v; }

__forceinline int IsBoss(unsigned short w) { return w & 0xF; }
__forceinline int IsChampion(unsigned short w) { return w & 0x10; }
__forceinline bool IsSpecial_1403E0D30(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (pData)
        return IsBoss(pData->wTypeFlags) || IsChampion(pData->wTypeFlags);
    return false;
}
__forceinline Info_1403E0D30 GetInfo_1403E0D30(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    Info_1403E0D30 tInfo;
    tInfo.nSlot = pGame->nSlot;
    tInfo.nVersion = pGame->nItemsTxtVersion;
    tInfo.n06 = pGame->n101;
    tInfo.n00 = pGame->n108;
    D2MonsterDataStrc* pData = GetMonsterData(pUnit);
    if (pData && (pData->nFlags30 & 4))
    {
        const InfoBlock_1403E0D30 tBlock = pData->tState.tBlock;
        return tBlock.tInfo;
    }
    return tInfo;
}

// 0x00000001403E0D30
void sub_00000001403E0D30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, unsigned short wFlags)
{
    if (!pRoom)
        return;

    const bool bSkip = (wFlags & 0x300) || IsSpecial_1403E0D30(pUnit);
    int nLevelId;
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonStatsTxt_1400670E0* pMonStats = sub_00000001400670E0(pUnit->tableIndex, pUnit->dwClassId);
        nLevelId = pRoom->data->pLevel->nLevelId;
        if (pMonStats && (pMonStats->nFlags3C & 0x40))
        {
            if (bSkip)
                return;
            const int nTarget = sub_00000001402EB4E0(pGame, nLevelId, pGame->nSlot, pGame->nItemsTxtVersion != 1) + 3;
            int nCurrent = 0;
            if (StatList* pStats = pUnit->pStatList)
            {
                if (StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, 12))
                    nCurrent = sub_000000014020BB70(pStats, 0xC0000, pRecord);
            }
            const int nLevel = Clamp_1403DDAC0(nCurrent + 3, nCurrent, Max_1403DDAC0(nCurrent, nTarget));
            if (D2MonsterDataStrc* pData = GetMonsterData(pUnit))
            {
                State_1403E0D30 tState = pData->tState;
                tState.nLevelDelta = nLevel - nCurrent;
                pData->tState = tState;
            }
            STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pUnit), 12, nLevel, 0);
            return;
        }
    }
    else
    {
        nLevelId = pRoom->data->pLevel->nLevelId;
    }
    if (bSkip)
        return;

    Region_1403E0D30* pRegion = pGame->pRegions[nLevelId];
    if (!pRegion || !pRegion->bActive)
        return;
    const unsigned char nUMod = pRegion->nUMod;
    if (nUMod < 1 || nUMod > 44)
        return;
    if (D2MonsterDataStrc* pData = GetMonsterData(pUnit))
    {
        for (long long i = 0; i < 9; ++i)
        {
            if (pData->nMonUMods[i] == nUMod)
                return;
        }
    }

    const Info_1403E0D30 tInfo = GetInfo_1403E0D30(pGame, pUnit);
    D2DataTablesStrc* pTables = GetTables(pGame->nItemsTxtVersion);
    const D2MonUModTxt* pRecord = nUMod < pTables->nMonUModTxtRecordCount ? &pTables->pMonUModTxt[nUMod] : nullptr;
    if (!sub_00000001403D6A20(pUnit, pRecord, tInfo.nVersion != 1))
        return;
    if (nUMod == 30 && g_0000000141574260[1])
        g_0000000141574260[1](pUnit, 1, 0);
    if (D2MonsterDataStrc* pData = GetMonsterData(pUnit))
    {
        unsigned char* pUMods = pData->nMonUMods;
        for (int i = 0; i < 9; ++i)
        {
            if (!pUMods[i])
            {
                pUMods[(unsigned int)i] = nUMod;
                if (g_0000000141574260[nUMod])
                    g_0000000141574260[nUMod](pUnit, nUMod, 0);
                return;
            }
        }
    }
}
