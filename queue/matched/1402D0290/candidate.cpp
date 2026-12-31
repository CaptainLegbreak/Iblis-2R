#include "D2Assert.h"

// After Iblis-Codex's D2GAME_PickupGold (1.14d 0x0055C850, Source/D2Game/ITEMS/ItemMode.cpp). In D2R the unit
// comes second, the pile third, and the rest is dropped as a new pile with a sound instead of removing the pile here.

struct D2GameStrc;
struct StatRecord;
struct StatList;

struct D2UnitStrc
{
    int dwUnitType; // 0x00
    char _unk0x04[0x88 - 0x04];
    StatList* stats; // 0x88
    char _unk0x90[0xB2 - 0x90];
    unsigned short nSoundId; // 0xB2
    char _unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync; // 0xB8
    char _unk0xC0[0xD8 - 0xC0];
    void* pUnkD8; // 0xD8
    char _unk0xE0[0xE8 - 0xE0];
    int nOwnerType; // 0xE8
    int nOwnerId; // 0xEC
    char _unk0xF0[0x124 - 0xF0];
    unsigned int dwFlags;  // 0x124
    unsigned int secondaryFlags; // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nVersion; // 0x1BD
};

int sub_000000014023CC10(D2UnitStrc* unit);                                   // 0x000000014023CC10
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);            // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* stats, int nKey, StatRecord* pRecord); // 0x000000014020BB70
int sub_00000001402E4E00(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue, char* szBuffer,
                         void* pResult);                                             // 0x00000001402E4E00
int sub_000000014020E750(D2UnitStrc* unit, int stat, unsigned short layer);          // 0x000000014020E750
void sub_000000014020E6B0(D2UnitStrc* unit, int stat, int amount);                   // 0x000000014020E6B0
void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer); // 0x000000014020E5D0
D2UnitStrc* sub_000000014032BC80(D2GameStrc* game, int type, int id);                // 0x000000014032BC80
unsigned short sub_00000001403330E0(void* pUnkD8, D2UnitStrc* pPlayer);              // 0x00000001403330E0
int PARTY_ShareGoldDrop(D2GameStrc* pGame, D2UnitStrc* pUnit, int nGoldValue);      // 0x0000000140332DA0
void sub_0000000140262540(D2UnitStrc* pUnit);                                        // 0x0000000140262540

inline int STATLIST_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(stats, nStat << 16, pRecord);
}

struct DropResult_1402E4E00
{
    long long n00;
    long long n08;
};

inline void PLRTRADE_AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nSum = sub_000000014020E750(pUnit, nStat, 0) + nValue;
    if (nSum < 0 || (pUnit->dwUnitType == 0 && nSum > sub_000000014023CC10(pUnit)))
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
    else
        sub_000000014020E6B0(pUnit, nStat, nValue);
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit && (pUnit->secondaryFlags & 0x400))
        return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
    return nullptr;
}

inline unsigned short PARTY_GetPartyIdForUnit(D2UnitStrc* pUnit)
{
    if (!pUnit || !pUnit->pUnkD8 || pUnit->dwUnitType != 0)
        return 0xFFFF;
    return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nUpdateType, D2UnitStrc* pUpdateUnit)
{
    pUnit->nSoundId = static_cast<unsigned short>(nUpdateType);
    pUnit->pSoundSync = pUpdateUnit;
    sub_0000000140262540(pUnit);
    pUnit->dwFlags |= 0x400;
}

// 0x00000001402D0290
void D2GAME_PickupGold(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pGoldPile)
{
    const int nInventoryLimit = sub_000000014023CC10(pUnit);
    const int nUnitGold = STATLIST_GetBaseStat(pUnit, 14);
    const int nPileGold = STATLIST_GetBaseStat(pGoldPile, 14);
    int nRemainingGold = 0;
    int nPickedGold = nPileGold;
    if (nPileGold + nUnitGold > nInventoryLimit)
    {
        nPickedGold = nInventoryLimit - nUnitGold;
        nRemainingGold = nPileGold - nPickedGold;
    }

    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pGoldPile);
    if (pOwner && pOwner->dwUnitType == 0)
    {
        PLRTRADE_AddGold(pUnit, 14, nPickedGold);
    }
    else if (PARTY_GetPartyIdForUnit(pUnit) != 0xFFFF)
    {
        nRemainingGold = PARTY_ShareGoldDrop(pGame, pUnit, nPileGold);
    }
    else if (pUnit)
    {
        const int nNewGold = sub_000000014020E750(pUnit, 14, 0) + nPickedGold;
        if (nNewGold < 0)
            STATLIST_SetUnitStat(pUnit, 14, 0, 0);
        else if (!(pUnit->dwUnitType == 0 && nNewGold > sub_000000014023CC10(pUnit)))
        {
            sub_000000014020E6B0(pUnit, 14, nPickedGold);
        }
        else
        {
            STATLIST_SetUnitStat(pUnit, 14, 0, 0);
        }
    }

    if (nRemainingGold > 0)
    {
        char aBuffer[256];
        DropResult_1402E4E00 tResult;
        sub_00000001402E4E00(pGame, pUnit, nRemainingGold, aBuffer, &tResult);
        D2_ASSERT(pUnit);
        SUNIT_AttachSound(pUnit, 0x18, pUnit);
    }
}
