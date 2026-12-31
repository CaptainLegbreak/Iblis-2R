#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x17];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* pNextUnitEvent;              // 0x38
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int nState;                             // 0x20
    float fDelay;                     // 0x24
    char unk0x28[0x40];
    D2StatListStrc* pPrevious;              // 0x68
    char unk0x70[0x20];
    D2StatListStrc* first;              // 0x90
    D2StatListStrc* second;       // 0x98
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x80];
    D2StatListStrc* stats;                  // 0x088
    char unk0x90[0xB8];
    UnitEvent* pLinkedUnits;                // 0x148
};
struct UnitRecord
{
    char unk0x00[0x50];
    int minDelay;                       // 0x50
};
struct Game;
struct Unit;

UnitRecord* sub_000000014006E750(unsigned char nVersion, int nId);   // 0x000000014006E750
bool sub_0000000140364570(D2UnitStrc* pUnit, void* pState, D2StatListStrc* pStatList);   // 0x0000000140364570
// iblis: differs the same object, seen through the types this unit names
int sub_000000014024A500(D2UnitStrc* pUnit, int nExpireFrame, int nStacks, void* pfnRemove);   // 0x000000014024A500
// iblis: differs the same object, seen through the types this unit names
void EVENT_SetEvent(Game* pGame, Unit* pUnit, int type, unsigned int nFrame, int nParam, int nExtra, int nFlags);   // 0x00000001402EC310
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0

inline unsigned int UNITS_GetClassId(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline UnitEvent* UNITS_GetEventList(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    return pUnit->pLinkedUnits;

}

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int type, int nParam)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = UNITS_GetEventList(pUnit); pEvent; pEvent = pNext)
    {
        pNext = pEvent->pNextUnitEvent;
        if (pEvent->type == type && pEvent->nSkillId == nParam)
            sub_00000001402EB5B0(pGame, pEvent);
    }

}

inline D2StatListStrc* FindState(D2StatListStrc* pList, int nState)
{
    for (; pList; pList = pList->pPrevious)
    {
        if (pList->nState == nState)
            return pList;
    }
    return nullptr;
}

inline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats || pStats->dwFlags >= 0)
        return nullptr;
    for (D2StatListStrc* pList = pStats->first; pList; pList = pList->pPrevious)
    {
        if (pList->nState == nState)
            return pList;
    }
    for (D2StatListStrc* pList = pStats->second; pList; pList = pList->pPrevious)
    {
        if (pList->nState == nState)
            return pList;
    }
    return nullptr;

}

inline void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame)
{
    if (!pStatList)
        return;
    if (nExpireFrame > 0)
        pStatList->dwFlags |= 2;
    pStatList->fDelay = static_cast<float>(nExpireFrame);
}

// Gives a player one more stack of state 185, or renews it, and sets the time at which it ends.
// 0x0000000140364630
void sub_0000000140364630(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDuration, int nStacks)
{
    UnitRecord* pRecord = sub_000000014006E750(pGame->nItemsTxtVersion, UNITS_GetClassId(pUnit));
    if (pRecord)
        nDuration = pRecord->minDelay > nDuration ? pRecord->minDelay : nDuration;
    const int nExpireFrame = pGame->dwGameFrame + nDuration;
    const int nResult = sub_000000014024A500(pUnit, nExpireFrame, nStacks, &sub_0000000140364570);
    if (!nResult)
        return;
    if (nResult == 1)
        EVENT_DeleteEvent(pGame, pUnit, 12, 185);
    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 12, nExpireFrame, 185, 0, 0);
    STATLIST_SetExpireFrame(STATLIST_GetStatListFromUnitAndState(pUnit, 185), nExpireFrame);

}
