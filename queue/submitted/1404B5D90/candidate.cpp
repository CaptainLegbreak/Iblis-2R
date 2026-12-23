// Fires one of a unit's random events: with a 66 in 100 chance, picks a random entry from the event list at +0x78 of
// the argument's data and calls the handler for that entry's type.

#include "D2Assert.h"

struct Seed_1404B5D90
{
    unsigned int nLowSeed;      // 0x00
    unsigned int nHighSeed;     // 0x04
};

struct Unit_1404B5D90
{
    unsigned char pad0x0[0x28];
    Seed_1404B5D90 tSeed;   // 0x28
};

struct Event_1404B5D90
{
    int nType;   // 0x00
    int nParam1;   // 0x04
    int nParam2;   // 0x08
};

struct EventList_1404B5D90
{
    int nCount;   // 0x00
    Event_1404B5D90* pEvents;   // 0x08
};

struct Data_1404B5D90
{
    unsigned char pad0x0[0x78];
    EventList_1404B5D90* pEventList;   // 0x78
};

struct Args_1404B5D90
{
    Data_1404B5D90* pData;   // 0x00
};


typedef bool (*EventHandler_1404B5D90)(void* pGame, Unit_1404B5D90* pUnit, Args_1404B5D90* pArgs,
    Event_1404B5D90* pEvent);
extern EventHandler_1404B5D90 const g_00000001417341C0[7];   // 0x00000001417341C0

inline unsigned int SEED_RollRandomNumber(Seed_1404B5D90* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
}
inline unsigned int RollLimited(Unit_1404B5D90* pUnit, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(&pUnit->tSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(&pUnit->tSeed) & (nMax - 1);
}
// 0x00000001404B5D90
bool sub_00000001404B5D90(void* pGame, Unit_1404B5D90* pUnit, Args_1404B5D90* pArgs)
{
    bool bResult = 0;
    EventList_1404B5D90* pList = pArgs->pData->pEventList;
    if (pList)
    {
        D2_ASSERT(pUnit);
        if (static_cast<int>(SEED_RollRandomNumber(&pUnit->tSeed) % 100) < 66)
        {
            if (!pList->nCount)
                return 0;
            int nIndex = RollLimited(pUnit, pList->nCount);
            Event_1404B5D90* pEvent = &pList->pEvents[nIndex];
            if (static_cast<unsigned int>(pEvent->nType) > 6)
                return 0;
            if (g_00000001417341C0[pEvent->nType])
                bResult = g_00000001417341C0[pEvent->nType](pGame, pUnit, pArgs, pEvent);
        }
    }
    return bResult;
}
