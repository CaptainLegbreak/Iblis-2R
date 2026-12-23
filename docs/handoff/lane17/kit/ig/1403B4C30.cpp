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
struct D2UnitDataStrc
{
    char p00[0x94];
    unsigned int nUserId;                   // 0x94
};
struct AttachArgs
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    char p10[0x14];
    int nUnk24;                             // 0x24
    int nUnk28;                             // 0x28
};
struct AttachExtra
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2UnitDataStrc* pUnitData;              // 0x010
    char p18[0x10C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char p12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
};
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403757F0
// iblis: differs the game structure goes by one name in this unit
void Kill(void* pGame, void* pUnit, D2UnitStrc* pTarget, int nArg4);   // 0x0000000140399A60
// iblis: differs the third argument is a unit here, its bits are not cut to an int
void sub_0000000140363A00(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5, AttachExtra* pExtra);   // 0x0000000140363A00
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

inline unsigned int GetUserId(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnitData->nUserId;
}

inline void SetUserId(D2UnitStrc* pUnit, unsigned int nId)
{
    D2_ASSERT(pUnit);
    pUnit->pUnitData->nUserId = nId;
}

inline int GetId(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->id : -1;
}

inline void Attach(D2GameStrc* pGame, D2UnitStrc* pTarget, D2UnitStrc* pUnit, int nArg4, int nArg5)
{
    AttachExtra tExtra;
    tExtra.p00 = nullptr;
    tExtra.n08 = 0;
    sub_0000000140363A00(pGame, pTarget, pUnit, nArg4, nArg5, &tExtra);
}

// 0x00000001403B4C30
void sub_00000001403B4C30(D2GameStrc* pGame, AttachArgs* pArgs, D2UnitStrc* pUnit)
{
    if (!(pArgs->dwFlags & 8) && pUnit)
        pUnit->dwFlagEx |= 0x80000000;
    if (pArgs->dwFlags & 2)
    {
        D2UnitStrc* pTarget = pArgs->pTarget;
        if (D2UnitStrc* pUser = FindUnit(pGame, 1, GetUserId(pTarget)))
        {
            if (pUser->secondaryFlags & 0x100)
                Remove(pGame, pUser);
            else
            {
                pUser->dwFlagEx |= 0x4000000;
                Kill(pGame, pUser, pTarget, 1);
            }
        }
        SetUserId(pTarget, -1);
        SetUserId(pArgs->pTarget, GetId(pUnit));
    }
    Attach(pGame, pArgs->pTarget, pUnit, pArgs->nUnk24, pArgs->nUnk28 < 1 ? 1 : pArgs->nUnk28);
}
