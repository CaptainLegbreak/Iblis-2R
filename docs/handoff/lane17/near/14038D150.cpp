#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    unsigned int nFrame;                    // 0x170
    char p174[0x20BC];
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
    char p10[0x14];
    unsigned char bUnk24;                   // 0x24
    char p25[7];
    int nUnk2C;                             // 0x2C
    char p30;
    unsigned char bUnk31;                   // 0x31
    char p32[2];
    unsigned int nObjectId[3];              // 0x34
    char p40[0x10];
    int nObjectMode[3];                     // 0x50
    unsigned char bObject[3];               // 0x5C
};
struct D2ObjectsTxt
{
    char p00[0x9C];
    unsigned int nFrameCount;               // 0x9C
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x14C];
    D2UnitStrc* pListNext;                  // 0x158
};
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
D2ObjectsTxt* sub_000000014029C050(unsigned char nVersion, unsigned int nIndex);   // 0x000000014029C050
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, unsigned int nFrame, void* pfn, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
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

// 0x000000014038D150
bool sub_000000014038D150(D2GameStrc* pGame, QuestData* pQuest)
{
    bool bMissing = false; if (!pQuest->nUnk2C && pQuest->bUnk31)
    {
    for (int i = 0; i < 3; ++i)
    {
        if (!pQuest->bObject[i])
            continue;
        D2UnitStrc* pObject = FindUnit(pQuest->pGame, 2, pQuest->nObjectId[i]);
        if (pObject)
        {
            UNITS_ChangeAnimMode(pObject, 1);
            D2ObjectsTxt* pRecord = sub_000000014029C050(pGame->nItemsTxtVersion, pObject->dwClassId);
            sub_0000000140336310(pGame, pObject, 1, pGame->nFrame + (pRecord->nFrameCount >> 8), nullptr, 0, 0, 0);
            pQuest->bObject[i] = 0;
            pQuest->nObjectMode[i] = 2;
        }
        else
            bMissing = true;
    }
        if (bMissing) return false;
    }
    pQuest->bUnk24 = 0;
    return true;
}
