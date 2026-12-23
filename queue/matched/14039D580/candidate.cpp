#include "D2Assert.h"

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    void Reset();

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            Reset();
        }
    }
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
inline void DamageCallbackStorage::Reset(){sub_000000014005F1C0((Tagged14005F1C0*)this);}
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct Client;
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
    char unk0x90[0x22];
    unsigned short nSoundId;             // 0xB2
    char unk0xB4[0x4];
    D2UnitStrc* pSoundSync;                // 0xB8
    char unk0xC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x95];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x1500];
    const int* pLimit_1500;                 // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
struct StatRecord;
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
int BaseStat(StatList*, int, StatRecord*);   // 0x0000000140250EA0
inline int STATLIST_GetUnitBaseStat(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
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
struct Unit;
struct Unit_363FA0;
struct D2PetInfo_363FA0
{
    char unk0x00[8];
    int hireling;                           // 0x08
};
struct Record_1402B5AA0
{
    char unk0x00[0x20];
    int nExpPerLevel;                       // 0x20
};
struct Target_14035EB80;
struct D2UnitStrc_14035AA10;
D2PetInfo_363FA0* sub_0000000140363FA0(Unit_363FA0* unit, int guid);   // 0x0000000140363FA0
Record_1402B5AA0* sub_00000001402B5AA0(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x00000001402B5AA0
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void sub_000000014035AA10(Target_14035EB80* t, D2UnitStrc_14035AA10* u, unsigned short id, int first, int last);   // 0x000000014035AA10
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
void MONSTERAI_UpdateMercStatsAndSkills(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pMerc, int nLevel);   // 0x000000014039EE50
struct Game;
void sub_000000014039E800(Game* pGame, Unit* pPlayer);   // 0x000000014039E800
void Trigger(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pDamage, DamageCallbackStorage* pCallback);   // 0x00000001403C9D70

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
inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSoundId, D2UnitStrc* pSoundSync)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundSync;
    pUnit->nSoundId = nSoundId;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

inline int UNITS_GetId(const D2UnitStrc* pUnit)
{
    int nId = -1;
    if (pUnit)
        nId = pUnit->id;
    return nId;
}

inline void* operator new(size_t, void* p) noexcept { return p; }
// non-original: the callback in a byte array of its size (the stack cookie comes from it).
struct CallbackScope
{
    alignas(8) unsigned char bytes[40];

    CallbackScope() { new (bytes) DamageCallbackStorage; }
    ~CallbackScope() { Get()->~DamageCallbackStorage(); }
    DamageCallbackStorage* Get() { return reinterpret_cast<DamageCallbackStorage*>(bytes); }
};
// Gives a hireling its share of experience, and the levels that come with it (never above the player's own).
// 0x000000014039D580
void SUNITDMG_AddExperienceForHireling(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pHireling, int nLevel, int nExperienceBonus)
{
    if (nExperienceBonus <= 0)
        return;
    D2PetInfo_363FA0* pPetInfo = sub_0000000140363FA0(reinterpret_cast<Unit_363FA0*>(pPlayer), UNITS_GetId(pHireling));
    if (!pPetInfo)
        return;
    Record_1402B5AA0* pRecord = sub_00000001402B5AA0(pGame->nItemsTxtVersion, pGame->nItemsTxtVersion != 1, pPetInfo->hireling, nLevel);
    if (!pRecord || nLevel >= STATLIST_UnitGetStatValue(pPlayer, 12, 0))
        return;
    const unsigned int nCurrentExp = STATLIST_GetUnitBaseStat(pHireling, 13, 0);
    const unsigned int nNewExp = nCurrentExp + 2 * nExperienceBonus;
    const int nMaxLevel = DATATBLS_GetMaxLevel(pGame->nItemsTxtVersion, 0) - 1;
    if (nLevel >= nMaxLevel)
        return;
    sub_0000000140254410(reinterpret_cast<Unit*>(pHireling), 13, nNewExp, 0);
    sub_000000014035AA10(reinterpret_cast<Target_14035EB80*>(SUNIT_GetClient(pPlayer)), reinterpret_cast<D2UnitStrc_14035AA10*>(pHireling), 13, nCurrentExp, nNewExp);
    int nNewLevel = nLevel;
    do
    {
        if (MONSTERS_GetHirelingExpForNextLevel(nNewLevel + 1, pRecord->nExpPerLevel) > nNewExp)
            break;
        ++nNewLevel;
    }
    while (nNewLevel < nMaxLevel);
    if (nNewLevel > nLevel)
    {
        MONSTERAI_UpdateMercStatsAndSkills(pGame, pPlayer, pHireling, nNewLevel);
        sub_000000014039E800(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pPlayer));
        SUNIT_AttachSound(pHireling, 0x62, pPlayer);
        CallbackScope tCallback;
        Trigger(pGame, 12, pHireling, nullptr, nullptr, tCallback.Get());
    }
}
