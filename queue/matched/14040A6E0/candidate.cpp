// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x68];
    D2UnitStrc* pTargetUnit;                // 0x70
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x4];
    int id;                                 // 0x008
    char unk0x0C[0xCC];
    D2GameStrc* pUnkD8;                      // 0x0D8
    char unk0xE0[0xDD];
    unsigned char tableIndex;         // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct StatList
{
    char unk0x00[0x1C];
    int flags;                            // 0x1C
};
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nLayerStatId, Record_1400DD5D0* pItemStatCost);   // 0x000000014020BB00
struct Record_1401B7560
{
    char unk0x00[0xA2];
    short nAuraState;                       // 0xA2
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x000000014032BC80
int sub_0000000140255660(D2UnitStrc* pUnit, int nState);   // 0x0000000140255660
// iblis: differs the same object under the type this unit uses
StatList* sub_000000014020EC20(D2UnitStrc* pUnit, int nState);   // 0x000000014020EC20
// iblis: differs the same object under the type this unit uses
void sub_000000014020D2B0(unsigned char nVersion, StatList* pStatList);   // 0x000000014020D2B0
// iblis: differs the same object under the type this unit uses
void STATLIST_FreeStatList(unsigned char nVersion, StatList* pStatList);   // 0x000000014020D610
// iblis: differs the name this unit needs
void SKILLS_RemoveStateAndRefreshPassives(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList);   // 0x0000000140363150

inline D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}

inline int STATLIST_GetStatValue(unsigned char nVersion, StatList* pStatList, int nStatId, unsigned short nLayer)
{
    if (!pStatList)
        return 0;
    Record_1400DD5D0* pItemStatCost = sub_00000001400DD5D0(nVersion, nStatId);
    if (!pItemStatCost)
        return 0;
    return sub_000000014020BB00(pStatList, (nStatId << 16) + nLayer, pItemStatCost);
}

inline void STATLIST_ExpireUnitStatlist(D2UnitStrc* pUnit, StatList* pStatList)
{
    sub_000000014020D2B0(pUnit->tableIndex, pStatList);
}

inline void STATLIST_FreeUnlinkedStatList(unsigned char nVersion, StatList* pStatList)
{
    if (pStatList->flags >= 0)
        STATLIST_FreeStatList(nVersion, pStatList);
}

// Removes from every unit the ended state's list names the aura state its caster gave it.
// 0x000000014040A6E0
void SKILLS_RemoveStateFromTargets(unsigned char nVersion, D2UnitStrc* pUnit, int nState, StatList* pStatList)
{
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pUnit);
    if (!pGame)
        return;
    const int nSkillId = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, 0x15E, 0);
    const Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxtRecord)
        return;
    const unsigned short nTargets = static_cast<unsigned short>(STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, 0x54, 0));
    for (unsigned short i = 0; i < nTargets; ++i)
    {
        const int nTargetType = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, 0x161, i);
        const int nTargetGUID = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pStatList, 0x162, i);
        D2UnitStrc* pTarget = sub_000000014032BC80(pGame, nTargetType, nTargetGUID);
        if (!pTarget || !sub_0000000140255660(pTarget, pSkillsTxtRecord->nAuraState))
            continue;
        StatList* pTargetList = sub_000000014020EC20(pTarget, pSkillsTxtRecord->nAuraState);
        if (!pTargetList)
            continue;
        const int nOwnerType = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pTargetList, 0x161, 0);
        const int nOwnerGUID = STATLIST_GetStatValue(pGame->nItemsTxtVersion, pTargetList, 0x162, 0);
        if (nOwnerType == pUnit->dwUnitType && nOwnerGUID == pUnit->id)
        {
            STATLIST_ExpireUnitStatlist(pTarget, pTargetList);
            STATLIST_FreeUnlinkedStatList(pGame->nItemsTxtVersion, pTargetList);
        }
    }
    SKILLS_RemoveStateAndRefreshPassives(nVersion, pUnit, nState, pStatList);
}
