#include "D2Assert.h"
struct D2GameStrc;
struct D2UnitStrc
{
    char unk0x00[0x08];
    unsigned int dwUnitId;                  // 0x08
    char unk0x0C[0x14C];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
};
struct QuestState_14040D7B0
{
    char unk0x00[0x12];
    unsigned char bActive;                  // 0x12
    char unk0x13[0x02];
    unsigned char nObjectState;             // 0x15
    char unk0x16[0x26];
    unsigned int nObjectGUID;               // 0x3C
    char unk0x40[0x04];
    short nMode;                            // 0x44
    char unk0x46[0x04];
    unsigned char bFirstMode;               // 0x4A
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
int sub_000000014040D650(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014040D650
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);   // 0x0000000140377260
void sub_000000014027F320(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320

// SUNIT_GetServerUnit, inlined: walks the unit's hash bucket for the GUID.
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppHead = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppHead)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppHead; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    }
    return nullptr;
}

// Marks the quest active and moves it to mode 2 (noting a first entry), updates every player, then sets the quest's
// object to mode 2 when its state is 1.
// 0x000000014040D7B0
void sub_000000014040D7B0(D2QuestDataStrc* pQuest, QuestState_14040D7B0* pState)
{
    pState->bActive = 1;
    if (!pState->nMode)
        pState->bFirstMode = 1;
    pState->nMode = 2;
    SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, sub_000000014040D650);
    if (pState->nObjectState != 1)
        return;
    D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuest->pGame, 2, pState->nObjectGUID);
    if (pObject)
        sub_000000014027F320(pObject, 2);
}
