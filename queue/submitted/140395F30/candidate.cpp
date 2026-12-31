#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct D2GameStrc;
struct D2ObjectsTxt
{
    char unk0x00[0x138];
    unsigned int nParam0;                   // 0x138
    char unk0x13C[4];
    unsigned int dwFlags;                   // 0x140
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x84];
    StatList* stats;                        // 0x088
    char unk0x90[0x22];
    unsigned short nSoundId;           // 0x0B2
    char unk0xB4[4];
    void* pUnkB8;                           // 0x0B8
    char unk0xC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x95];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FA50
int STATLIST_GetMaxManaFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FAB0
int STATLIST_GetMaxStaminaFromUnit(D2UnitStrc* pUnit);   // 0x000000014020FB10
void sub_00000001402F1020(D2UnitStrc* pUnit, int nStat, int nValue, D2UnitStrc* pTarget, unsigned short nLayer);   // 0x00000001402F1020
// iblis: differs the stat is an int here, as the callers have it; the definition narrows it
bool sub_0000000140377370(D2UnitStrc* pUnit);   // 0x0000000140377370
// iblis: differs the result is used as a truth value here
void sub_0000000140319DF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pfnCallback, void* pContext);   // 0x0000000140319DF0
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_0000000140377470(void* pUnused1, void* pUnused2, D2UnitStrc* pPet, bool* pbChanged);   // 0x0000000140377470
void sub_0000000140395EA0(void* pUnused1, void* pUnused2, D2UnitStrc* pPet, bool* pbChanged);   // 0x0000000140395EA0

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, nStat << 16, pRecord);
}

inline void SetStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer)
{
    STATLIST_SetUnitStat(pUnit, nStat, nValue, nLayer);
    sub_00000001402F1020(pUnit, nStat, nValue, pUnit, nLayer);
}

// Gives a player back a share of life, mana and stamina, as the well's record says, and does the same for the pets.
// 0x0000000140395F30
int sub_0000000140395F30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ObjectsTxt* pObjectsTxt)
{
    int bChanged = 0;
    const unsigned int nMaxLife = STATLIST_GetMaxLifeFromUnit(pUnit);
    const unsigned int nLife = STATLIST_GetUnitStat(pUnit, 6);
    const unsigned int dwFlags = pObjectsTxt->dwFlags;
    if (nLife < nMaxLife && (dwFlags & 2))
    {
        unsigned int nNew = nLife + (nMaxLife * pObjectsTxt->nParam0 >> 8);
        if (nNew > nMaxLife)
            nNew = nMaxLife;
        SetStat(pUnit, 6, nNew, 0);
        bChanged = 1;
    }
    const unsigned int nMaxMana = STATLIST_GetMaxManaFromUnit(pUnit);
    const unsigned int nMana = STATLIST_GetUnitStat(pUnit, 8);
    if (nMana < nMaxMana && (dwFlags & 1))
    {
        unsigned int nNew = nMana + (nMaxMana * pObjectsTxt->nParam0 >> 8);
        if (nNew > nMaxMana)
            nNew = nMaxMana;
        SetStat(pUnit, 8, nNew, 0);
        bChanged = 1;
    }
    const unsigned int nMaxStamina = STATLIST_GetMaxStaminaFromUnit(pUnit);
    const unsigned int nStamina = STATLIST_GetUnitStat(pUnit, 10);
    if (nStamina < nMaxStamina)
    {
        unsigned int nNew = nStamina + (nMaxStamina * pObjectsTxt->nParam0 >> 8);
        if (nNew > nMaxStamina)
            nNew = nMaxStamina;
        SetStat(pUnit, 10, nNew, 0);
        bChanged = 1;
    }
    if (sub_0000000140377370(pUnit))
        bChanged = 1;
    sub_0000000140319DF0(pGame, pUnit, &sub_0000000140395EA0, &bChanged);
    return bChanged;
}
