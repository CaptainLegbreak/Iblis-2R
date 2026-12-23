#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2ActiveRoomStrc;
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float flExpireFrame;                    // 0x24
    char unk0x28[0x40];
    D2StatListStrc* pNext;                  // 0x68
    char unk0x70[0x60];
    D2StatListStrc* first;             // 0xD0
    D2StatListStrc* second;            // 0xD8
};
struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListStrc* stats;            // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillsTxt
{
    char unk0x000[0x13C];
    short wOverlay;                         // 0x13C
};
struct D2TeleportArgsStrc
{
    int nIndex;                             // 0x00
    int nValue;                             // 0x04
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nCount;                             // 0x10
    bool bRemoveStates;                     // 0x14
    D2SkillsTxt* pSkillsTxt;                // 0x18
};

int Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0
// iblis: differs this caller tests the result, which the units that declare it void leave alone
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
int sub_000000014039F920(D2UnitStrc* pUnit, int nIndex, int nValue);   // 0x000000014039F920
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
struct List;
void STATLIST_FreeStatList(unsigned char nVersion, List* pStatList);   // 0x0000000140253270

inline D2StatListStrc* STATLIST_FindInList(D2StatListStrc* pList, int nState)
{
    for (; pList; pList = pList->pNext)
    {
        if (pList->nState == nState)
            return pList;
    }
    return nullptr;
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* stats = pUnit->stats;
    if (!stats)
        return nullptr;
    if (stats->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pList = stats->first; pList; pList = pList->pNext)
    {
        if (pList->nState == nState)
            return pList;
    }
    for (D2StatListStrc* pList = stats->second; pList; pList = pList->pNext)
    {
        if (pList->nState == nState)
            return pList;
    }
    return nullptr;
}

__forceinline void STATES_RemoveState(D2GameStrc* pGame, D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, nState);
    if (!pStatList)
        return;
    sub_0000000140252850(pUnit->nItemsTxtVersion, reinterpret_cast<void*>(pStatList));
    if (pStatList->dwFlags >= 0)
        STATLIST_FreeStatList(pGame->nItemsTxtVersion, reinterpret_cast<List*>(pStatList));
}

// Moves a unit to the next place of a teleporting skill, with its overlay, and takes three states from it when asked.
// 0x0000000140451E70
void sub_0000000140451E70(D2GameStrc* pGame, void* pUnused, D2UnitStrc* pUnit, D2TeleportArgsStrc* pArgs)
{
    if (!pUnit)
        return;
    if (!pArgs || pArgs->nCount <= 0)
        return;
    if (!Teleport(pGame, pUnit, nullptr, pArgs->nX, pArgs->nY, 0, 0))
        return;
    UNITS_SetOverlay(pUnit, pArgs->pSkillsTxt->wOverlay);
    if (pArgs->nIndex)
        sub_000000014039F920(pUnit, pArgs->nIndex, pArgs->nValue);
    sub_000000014042C5B0(pGame, pUnit, 1);
    if (pArgs->bRemoveStates)
    {
        STATES_RemoveState(pGame, pUnit, 21);
        STATES_RemoveState(pGame, pUnit, 1);
        STATES_RemoveState(pGame, pUnit, 11);
    }
    --pArgs->nCount;
}
