// MONSTERAI_UpdateMercStatsAndSkills: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterAI.cpp), with the
// helpers of the verified 0x14039D580 and D2R's hireling record (four resistances, a damage-per-level for both ends).
#include "D2Assert.h"
#include <cstring>

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Client
{
    int nClientId;                          // 0x00
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    Client* pClient;                        // 0xF0
};
struct StatList;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x11F0];
    int nSkillCount;              // 0x11F0
    char unk0x11F4[0x1500 - 0x11F4];
    const int* pLimit_1500;                 // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

struct D2HirelingTxt
{
    char unk0x00[0x1C];
    int nHirelingLevel;                     // 0x1C
    int nExpPerLevel;                       // 0x20
    int dwHitpoints;                        // 0x24
    int dwHitpointsPerLvl;                  // 0x28
    int dwDefense;                          // 0x2C
    int dwDefensePerLvl;                    // 0x30
    int nStr;                               // 0x34
    int nStrPerLvl;                         // 0x38
    int nDex;                               // 0x3C
    int nDexPerLvl;                         // 0x40
    int dwAttackRate;                       // 0x44
    int dwAttackRatePerLvl;                 // 0x48
    int nDmgMin;                            // 0x4C
    int nDmgMax;                            // 0x50
    int nDmgPerLvl;                         // 0x54
    int dwResistFire;                       // 0x58
    int dwResistFirePerLvl;                 // 0x5C
    int dwResistCold;                       // 0x60
    int dwResistColdPerLvl;                 // 0x64
    int dwResistLightning;                  // 0x68
    int dwResistLightningPerLvl;            // 0x6C
    int dwResistPoison;                     // 0x70
    int dwResistPoisonPerLvl;               // 0x74
    char unk0x78[0x90 - 0x78];
    int dwSkill[6];                         // 0x90
    char unk0xA8[0xD8 - 0xA8];
    signed char nMode[6];                   // 0xD8
    signed char nLevel[6];                  // 0xDE
    signed char nSLvlPerLvl[6];             // 0xE4
};

struct D2SkillsTxt
{
    char unk0x00[0x214];
    short wReqLevel;                        // 0x214
};

struct D2MessageStrc
{
    unsigned char nMenu;                    // 0x00
    unsigned char pad0x01;                  // 0x01
    unsigned short nStringId;               // 0x02
};

struct D2MessageListStrc
{
    unsigned char bCount;                   // 0x00
    unsigned char pad0x01;                  // 0x01
    D2MessageStrc pMessages[8];             // 0x02
};

#pragma pack(push, 1)
struct D2GSPacketSrv27
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitGUID;                // 0x02
    D2MessageListStrc tMessageList;         // 0x06
};
#pragma pack(pop)

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
struct Target_14035EB80;
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

struct Game;
struct Unit;
struct StatRecord;
struct Record_1401B7560;
struct Unit_363FA0;
struct D2PetInfo_363FA0
{
    char unk0x00[8];
    int hireling;                           // 0x08
};
Unit* sub_0000000140365500(Game* pGame, Unit* pPlayer, int nPetType, int nIndex);   // 0x0000000140365500
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
int BaseStat(StatList*, int, StatRecord*);   // 0x0000000140250EA0
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
D2PetInfo_363FA0* sub_0000000140363FA0(Unit_363FA0* unit, int guid);   // 0x0000000140363FA0
D2HirelingTxt* sub_00000001402B5AA0(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x00000001402B5AA0
// iblis: differs the same object, seen through the types this unit names
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
void sub_00000001403B5790(Unit* pUnit, int nSkillId, int nSkillLevel, int bRemove);   // 0x00000001403B5790

// The helpers defined inline have no call here: the link inlined them (bodies from the verified 0x14039D580).
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}

// The player's level is read and never used: the link dropped the sum and kept the record lookup, which can assert.
inline void STATLIST_UnitGetStatValueUnused(const D2UnitStrc* pUnit, int nStat)
{
    if (pUnit->stats)
        sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
}

__forceinline int STATLIST_GetUnitBaseStat(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    return BaseStat(stats, (nStat << 16) + nLayer, pRecord);
}

inline int DATATBLS_GetMaxLevel(unsigned char nVersion, int nClass)
{
    return DATATBLS_GetDataTables(nVersion)->pLimit_1500[nClass];
}

inline Client* SUNIT_GetClient(const D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return nullptr;
    return pUnit->pPlayerData->pClient;
}

inline unsigned int MONSTERS_GetHirelingExpForNextLevel(int nLevel, int nExpPerLevel)
{
    return nExpPerLevel * (nLevel + 1) * nLevel * nLevel;
}

inline void D2GAME_PACKETS_SendPacket0x27(Client* pClient, const D2GSPacketSrv27& tPacket)
{
    unsigned char aBuffer[sizeof(D2GSPacketSrv27)];
    memcpy(aBuffer, &tPacket, sizeof(aBuffer));
    if (!pClient)
        return;
    sub_000000014035FA10(reinterpret_cast<Target_14035EB80*>(pClient));
    StringRange_14035EB80 tRange = { reinterpret_cast<const char*>(aBuffer), reinterpret_cast<const char*>(aBuffer) + sizeof(aBuffer) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nClientId, &tRange);
}

inline void AITACTICS_AddMessage(D2UnitStrc* pUnit, D2UnitStrc* pScrollTarget, unsigned short wMessage)
{
    Client* pClient = SUNIT_GetClient(pScrollTarget);
    D2GSPacketSrv27 packet27;
    packet27.nHeader = 0x27;
    packet27.nUnitType = 1;
    packet27.tMessageList = {};
    packet27.dwUnitGUID = pUnit->id;
    packet27.tMessageList.pMessages[0].nMenu = 3;
    packet27.tMessageList.bCount = 1;
    packet27.tMessageList.pMessages[0].nStringId = wMessage;
    D2GAME_PACKETS_SendPacket0x27(pClient, packet27);
}

// 0x000000014039EE50
void MONSTERAI_UpdateMercStatsAndSkills(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pMerc, int nLevel)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pPlayer);
    D2_ASSERT(pPlayer->dwUnitType == 0);

    D2UnitStrc* pHireling = pMerc;
    if (!pHireling)
    {
        pHireling = reinterpret_cast<D2UnitStrc*>(sub_0000000140365500(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pPlayer), 7, 0));
        if (!pHireling)
        {
            return;
        }
    }

    STATLIST_UnitGetStatValueUnused(pPlayer, 12);
    const int nHirelingLevel = STATLIST_UnitGetStatValue(pHireling, 12, 0);
    if (!nLevel)
    {
        nLevel = nHirelingLevel + 1;
    }

    AITACTICS_AddMessage(pHireling, pPlayer, 0xD7C);
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 12, nLevel, 0);

    D2PetInfo_363FA0* pPetInfo = sub_0000000140363FA0(reinterpret_cast<Unit_363FA0*>(pPlayer), pHireling->id);
    D2HirelingTxt* pHirelingTxtRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, pPetInfo->hireling, nLevel);
    if (!pHirelingTxtRecord)
    {
        return;
    }

    const int nLevelUps = nLevel - pHirelingTxtRecord->nHirelingLevel;

    const int nNextExp = nLevel >= DATATBLS_GetMaxLevel(pGame->nItemsTxtVersion, 0) - 1 ? 0 : MONSTERS_GetHirelingExpForNextLevel(nLevel + 1, pHirelingTxtRecord->nExpPerLevel);
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 30, nNextExp, 0);

    const int nExperience = MONSTERS_GetHirelingExpForNextLevel(nLevel, pHirelingTxtRecord->nExpPerLevel);
    if (STATLIST_UnitGetStatValue(pHireling, 13, 0) < nExperience)
    {
        STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 13, nExperience, 0);
    }

    int nStrength = pHirelingTxtRecord->nStr + nLevelUps * pHirelingTxtRecord->nStrPerLvl / 8;
    nStrength = nStrength < 10 ? 10 : nStrength;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 0, nStrength, 0);

    int nDexterity = pHirelingTxtRecord->nDex + nLevelUps * pHirelingTxtRecord->nDexPerLvl / 8;
    nDexterity = nDexterity < 10 ? 10 : nDexterity;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 2, nDexterity, 0);

    int nHitpoints = (pHirelingTxtRecord->dwHitpoints << 8) + nLevelUps * (pHirelingTxtRecord->dwHitpointsPerLvl << 8);
    nHitpoints = nHitpoints < 0x2800 ? 0x2800 : nHitpoints;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 7, nHitpoints, 0);
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 6, nHitpoints, 0);

    int nDefense = pHirelingTxtRecord->dwDefense + nLevelUps * pHirelingTxtRecord->dwDefensePerLvl;
    nDefense = nDefense < 0 ? 0 : nDefense;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 31, nDefense, 0);

    int nMinDamage = pHirelingTxtRecord->nDmgMin + nLevelUps * pHirelingTxtRecord->nDmgPerLvl / 8;
    nMinDamage = nMinDamage < 0 ? 0 : nMinDamage;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 185, nMinDamage, 0);

    int nMaxDamage = pHirelingTxtRecord->nDmgMax + nLevelUps * pHirelingTxtRecord->nDmgPerLvl / 8;
    nMaxDamage = nMaxDamage < 1 ? 1 : nMaxDamage;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 186, nMaxDamage, 0);

    int nAttackRate = pHirelingTxtRecord->dwAttackRate + nLevelUps * pHirelingTxtRecord->dwAttackRatePerLvl;
    nAttackRate = nAttackRate < 0 ? 0 : nAttackRate;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 19, nAttackRate, 0);

    int nResist = pHirelingTxtRecord->dwResistFire + nLevelUps * pHirelingTxtRecord->dwResistFirePerLvl / 4;
    nResist = nResist < 0 ? 0 : nResist;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 39, nResist, 0);

    nResist = pHirelingTxtRecord->dwResistCold + nLevelUps * pHirelingTxtRecord->dwResistColdPerLvl / 4;
    nResist = nResist < 0 ? 0 : nResist;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 43, nResist, 0);

    nResist = pHirelingTxtRecord->dwResistLightning + nLevelUps * pHirelingTxtRecord->dwResistLightningPerLvl / 4;
    nResist = nResist < 0 ? 0 : nResist;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 41, nResist, 0);

    nResist = pHirelingTxtRecord->dwResistPoison + nLevelUps * pHirelingTxtRecord->dwResistPoisonPerLvl / 4;
    nResist = nResist < 0 ? 0 : nResist;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 45, nResist, 0);

    int nHpRegen = STATLIST_GetUnitBaseStat(pHireling, 7, 0) / 2000;
    nHpRegen = nHpRegen < 0 ? 0 : nHpRegen;
    STATLIST_SetUnitStat(reinterpret_cast<Unit*>(pHireling), 74, nHpRegen, 0);

    for (int i = 0; i < 6; ++i)
    {
        if (pHirelingTxtRecord->dwSkill[i] <= 0 || pHirelingTxtRecord->dwSkill[i] >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nSkillCount || pHirelingTxtRecord->nMode[i] >= 16)
        {
            return;
        }

        const int nSkillId = pHirelingTxtRecord->dwSkill[i];
        D2SkillsTxt* pSkillsTxtRecord = reinterpret_cast<D2SkillsTxt*>(sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId));
        if (pSkillsTxtRecord && nLevel >= pSkillsTxtRecord->wReqLevel)
        {
            int nSkillLevel = pHirelingTxtRecord->nLevel[i] + (nLevelUps * pHirelingTxtRecord->nSLvlPerLvl[i] >> 5);
            nSkillLevel = nSkillLevel > 0 ? nSkillLevel : 0;
            if (nSkillLevel > 0)
            {
                sub_00000001403B5790(reinterpret_cast<Unit*>(pHireling), nSkillId, nSkillLevel, 0);
            }
        }
    }
}
