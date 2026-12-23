// Iblis-Codex PLRSAVE2_ReadMercData (1.14d 0x0056AA50, Source/D2Game/PLAYER/PlrSave2.cpp), made x64.
#include "D2Assert.h"
#include <cstring>

struct StatList;
struct StatRecord;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    char p0C[0x7C];
    StatList* stats;                        // 0x88
    char p90[0x94];
    unsigned int dwFlagEx;                  // 0x124
    char p128[0x95];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_1402B5AA0
{
    char unk0x00[8];
    int nClassId;                           // 0x008
    char unk0x0C[0x14];
    int nExpPerLevel;                       // 0x020
    char unk0x24[0x128];
    unsigned short nFirstName;              // 0x14C
    unsigned short nNameLast;               // 0x14E
};
struct D2MercSaveDataStrc
{
    unsigned int nFlags;                    // 0x00
    unsigned int nSeed;                     // 0x04
    unsigned short wName;                   // 0x08
    unsigned short nHirelingId;             // 0x0A
    unsigned int nExperience;               // 0x0C
};
struct PetInfo
{
    int nSeed;
    int nName;
    int nHirelingId;
};
struct D2DataTablesStrc
{
    char unk0x00[0x1500];
    int* pExperience;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nLayerStat, StatRecord* pRecord);   // 0x0000000140250F10
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
Record_1402B5AA0* sub_00000001402B5AA0(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x00000001402B5AA0
void sub_0000000140363BB0(D2UnitStrc* pPlayer, int nType, int nUnitId, PetInfo* pInfo);   // 0x0000000140363BB0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
void sub_0000000140378920(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x0000000140378920
void sub_000000014039EE50(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pMerc, int nLevel);   // 0x000000014039EE50
void sub_00000001403AB0F0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403AB0F0
void sub_00000001403BAAC0(D2UnitStrc* pUnit, unsigned short nStat, int nValue);   // 0x00000001403BAAC0
D2UnitStrc* D2GAME_MERCS_Create(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned short nName, int nSeed, unsigned short nId, int nBaseMonster, int bDead);   // 0x00000001403BE890

// Statlist.cpp, inlined by LTCG
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStatId);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// DataTbls.cpp, inlined by LTCG
inline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->pExperience[nClass];
}

// Monsters.cpp, inlined by LTCG
inline unsigned int MONSTERS_GetHirelingExpForNextLevel(int nLevel, int nExpPerLevel)
{
    return (nLevel + 1) * nExpPerLevel * nLevel * nLevel;
}

// 0x00000001403A6A70
D2UnitStrc* PLRSAVE2_ReadMercData(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2MercSaveDataStrc* pData, unsigned int dwVersion)
{
    if (!pData->nExperience && !pData->nSeed && !pData->wName)
        return nullptr;

    D2MercSaveDataStrc hirelingData;
    void* const tArg1 = &hirelingData;
    memcpy(tArg1, pData, sizeof(hirelingData));

    Record_1402B5AA0* pHirelingTxtRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, hirelingData.nHirelingId, 1);
    if (!pHirelingTxtRecord)
        return nullptr;

    hirelingData.wName += pHirelingTxtRecord->nFirstName;
    if (hirelingData.wName > pHirelingTxtRecord->nNameLast)
        hirelingData.wName = pHirelingTxtRecord->nFirstName;

    const unsigned int bDead = hirelingData.nFlags & 0x10000;
    D2UnitStrc* pMerc = D2GAME_MERCS_Create(pGame, pPlayer, hirelingData.wName, hirelingData.nSeed, hirelingData.nHirelingId, pHirelingTxtRecord->nClassId, bDead);
    if (!pMerc)
        return nullptr;

    PetInfo petInfo;
    petInfo.nSeed = hirelingData.nSeed;
    petInfo.nName = hirelingData.wName;
    petInfo.nHirelingId = hirelingData.nHirelingId;
    sub_0000000140363BB0(pPlayer, 7, pMerc->id, &petInfo);

    // The player's level is read and not used; the link dropped the total (0x140250F10 reads nothing it changes)
    // and kept only the record lookup.
    if (pPlayer && pPlayer->stats)
        sub_00000001400F94C0(pPlayer->tableIndex, 12);

    const int nMaxLevel = DATATBLS_GetMaxLevel(pGame->nItemsTxtVersion, 0);
    int nLevel = 1;

    if ((unsigned int)STATLIST_UnitGetStatValue(pMerc, 13, 0) < hirelingData.nExperience)
        STATLIST_SetUnitStat(pMerc, 13, hirelingData.nExperience, 0);

    sub_00000001403BAAC0(pMerc, 13, hirelingData.nExperience);

    pHirelingTxtRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, hirelingData.nHirelingId, 1);
    while (pHirelingTxtRecord)
    {
        const int nNextLevel = nLevel + 1;
        if (nNextLevel > nMaxLevel || hirelingData.nExperience < MONSTERS_GetHirelingExpForNextLevel(nNextLevel, pHirelingTxtRecord->nExpPerLevel))
        {
            sub_000000014039EE50(pGame, pPlayer, pMerc, nLevel);

            if (bDead)
            {
                pMerc->dwFlagEx |= 0x10000;
                sub_0000000140378920(pGame, pMerc, 12);
                sub_00000001403AB0F0(pGame, pMerc);
            }

            D2_ASSERT(sub_000000014027D6D0(pMerc));
            return pMerc;
        }

        nLevel = nNextLevel;
        pHirelingTxtRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, hirelingData.nHirelingId, nLevel);
    }

    Remove(pGame, pMerc);
    return nullptr;
}
