#include "D2Assert.h"
struct Object_140225C70;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                         // 0x0C
    char pad10[0x38 - 0x10];
    Object_140225C70* pPath;                // 0x38
};
struct D2QuestRecordStrc
{
    unsigned char* pFlags;                  // 0x00
};
struct Unit_1400D95C0;
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402818C0
void sub_0000000140225C70(Object_140225C70* pObject);   // 0x0000000140225C70
void sub_00000001400B5040(int nArg, Unit_1400D95C0* pUnit, int nX, int nY);   // 0x00000001400B5040
int STATLIST_DeactivateTemporaryStates(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
void sub_00000001400CB3B0(D2UnitStrc* pUnit, int nMode);   // 0x00000001400CB3B0

static __forceinline int UNITS_GetMode(const D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
static __forceinline Object_140225C70* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pPath;
}
static __forceinline int QUESTRECORD_GetQuestState(const D2QuestRecordStrc* pRecord, int nQuest, int nState)
{
    D2_ASSERT(pRecord);
    const int nBit = nQuest * 16 + nState;
    return pRecord->pFlags[nBit >> 3] & (1 << (nBit & 7));
}

// Operating an object of the quest: when the player stands near it, stops the player, tells the server and opens the object here at once.
// 0x00000001400CFD70
bool sub_00000001400CFD70(D2UnitStrc* pObject)
{
    if (!UNITS_GetMode(pObject))
    {
        D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (pPlayer && QUESTRECORD_GetQuestState(g_0000000141DEBD08, 39, 0) && !QUESTRECORD_GetQuestState(g_0000000141DEBD08, 39, 4)
            && UNITS_GetDistanceToOtherUnit(pObject, sub_000000014006B290(g_PlayerIndex)) < 25)
        {
            if (UNITS_GetPath(pPlayer))
                sub_0000000140225C70(UNITS_GetPath(pPlayer));
            sub_00000001400B5040(0x41, (Unit_1400D95C0*)pPlayer, 2, pObject->dwUnitId);
            STATLIST_DeactivateTemporaryStates(pObject, 2);
            sub_00000001400CB3B0(pObject, 0);
        }
    }
    return true;
}
