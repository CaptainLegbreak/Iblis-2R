#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct QuestData
{
    char p00[8];
    D2GameStrc* pGame;                      // 0x08
    char p10[0x40];
    unsigned int nObjectId50;               // 0x50
    unsigned int nObjectId54;               // 0x54
    char p58[0xF];
    unsigned char bObject67;                // 0x67
    unsigned char bObject68;                // 0x68
    char p69[7];
    unsigned char bUnk70;                   // 0x70
    unsigned char bUnk71;                   // 0x71
    unsigned char bUnk72;                   // 0x72
    char p73;
    int nObjectMode;                        // 0x74
    char p78[0xA];
    unsigned char bUnk82;                   // 0x82
};
typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    int mode;                               // 0x00C
    char p10[0x148];
    D2UnitStrc* pListNext;                  // 0x158
};
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
int sub_00000001404245C0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001404245C0
void sub_000000014037BEE0(D2GameStrc* pGame, void* pUnused, unsigned short nQuestEvent, unsigned char nActs);   // 0x000000014037BEE0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

// Starts a quest's last stage: opens its two objects, tells every monster and, once, closes quest event 0x92.
// 0x0000000140424A50
void sub_0000000140424A50(QuestData* pQuest)
{
    if (pQuest->bObject68 == 1)
    {
        D2UnitStrc* pObject = FindUnit(pQuest->pGame, 2, pQuest->nObjectId54);
        if (pObject && pObject->dwClassId == 0x1A)
        {
            if (pObject->mode != 3)
            {
                UNITS_ChangeAnimMode(pObject, 3);
                pQuest->nObjectMode = 3;
            }
        }
        else
            pQuest->nObjectMode = 3;
    }
    else
        pQuest->nObjectMode = 3;
    if (pQuest->bObject67 == 1)
        if (D2UnitStrc* pObject2 = FindUnit(pQuest->pGame, 2, pQuest->nObjectId50))
            UNITS_ChangeAnimMode(pObject2, 1);
    SUNIT_IterateUnitsOfType(pQuest->pGame, 1, nullptr, sub_00000001404245C0);
    if (!pQuest->bUnk82)
        sub_000000014037BEE0(pQuest->pGame, nullptr, 0x92, 0);
    if (!pQuest->bUnk71)
        pQuest->bUnk72 = 1;
    pQuest->bUnk70 = 1;
}
