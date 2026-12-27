#include "D2Assert.h"

struct D2StatListStrc
{
    char aUnk00[0x1C];
    int nFlags;                             // 0x1C  below 0: an extended list
    int nState;                             // 0x20
    char aUnk24[0x68 - 0x24];
    D2StatListStrc* pNextLink;              // 0x68
    char aUnk70[0x90 - 0x70];
    D2StatListStrc* first;            // 0x90
    D2StatListStrc* second;               // 0x98
};

struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    char aUnk04[4];
    int nUnitId;                            // 0x08
    char aUnk0C[0x88 - 0x0C];
    D2StatListStrc* stats;            // 0x88
    char aUnk90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

D2StatListStrc* sub_000000014020D7D0(void*, int, int, int);   // 0x000000014020D7D0
// iblis: differs the same objects under the type names this unit uses
void Merge(D2UnitStrc*, D2StatListStrc*, int);   // 0x000000014020DFF0
int STATLIST_SetStatValue(unsigned char, D2StatListStrc*, int, int, unsigned short);   // 0x000000014020E3E0
// iblis: differs the same objects under the type names this unit uses

inline bool FindState(D2StatListStrc* pListEx, int nState, D2StatListStrc** ppFound)
{
    for (D2StatListStrc* pList = pListEx->first; pList; pList = pList->pNextLink)
    {
        if (pList->nState == nState)
        {
            *ppFound = pList;
            return true;
        }
    }
    for (D2StatListStrc* pList = pListEx->second; pList; pList = pList->pNextLink)
    {
        if (pList->nState == nState)
        {
            *ppFound = pList;
            return true;
        }
    }
    return false;
}

inline D2StatListStrc* GetStateList(D2UnitStrc* pUnit, int nState)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pListEx = pUnit->stats;
    if (pListEx && pListEx->nFlags < 0)
    {
        D2StatListStrc* pFound;
        if (FindState(pListEx, nState, &pFound))
            return pFound;
    }
    return nullptr;
}

// Sets stat 367 on the unit's list for state 189, making the list first when there is none.
// 0x00000001403E12D0
void sub_00000001403E12D0(D2UnitStrc* pUnit, int nValue)
{
    if (!nValue)
        return;
    D2StatListStrc* pList = GetStateList(pUnit, 189);
    if (!pList)
    {
        pList = sub_000000014020D7D0(nullptr, 0, pUnit->nUnitType, pUnit->nUnitId);
        if (!pList)
            return;
        pList->nState = 189;
        Merge(pUnit, pList, 1);
    }
    STATLIST_SetStatValue(pUnit->nVersion, pList, 367, nValue, 0);
}
