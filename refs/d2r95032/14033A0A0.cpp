#include "D2Assert.h"

struct D2GameStrc;
struct D2MinionListStrc
{
    int dwMinionGUID;                       // 0x00
    D2MinionListStrc* pNext;                // 0x08
};
struct D2AiControlStrc
{
    char unk0x00[0x38];
    unsigned short nAiFlags;                // 0x38
    char unk0x3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
    D2MinionListStrc* pMinionList;          // 0x70
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
struct Allocator_14033A0A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

inline int UnitType(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
inline int UnitId(D2UnitStrc* pUnit) { return pUnit ? pUnit->id : -1; }

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline void FreeMinion(D2MinionListStrc* pNode)
{
    sub_00000001407D0100();
    ((Allocator_14033A0A0*)((char*)&allocator))->Free(pNode);
}
inline void AIUTIL_ToggleAiControlFlag(D2AiControlStrc* pAiControl, unsigned short nFlag, int bSet)
{
    if (bSet)
        pAiControl->nAiFlags |= nFlag;
    else
        pAiControl->nAiFlags &= ~nFlag;
}
inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerGUID, int nOwnerType, int bSetFlag1, int bSetFlag2)
{
    if (UnitType(pUnit) == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        AIUTIL_ToggleAiControlFlag(pAiControl, 2, bSetFlag2);
        AIUTIL_ToggleAiControlFlag(pAiControl, 1, bSetFlag1);
        pAiControl->dwOwnerGUIDEx = nOwnerGUID;
        pAiControl->dwOwnerTypeEx = nOwnerType;
        pAiControl->pGame = pGame;
    }
}

// Gives a monster a new owner and minion list, freeing the list it had. A monster whose new owner itself belongs to
// a player is left without an owner instead.
// 0x000000014033A0A0
void sub_000000014033A0A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerGUID, int nUnused, int bSetFlag1, int bSetFlag2, D2MinionListStrc* pMinionList)
{
    if (UnitType(pUnit) != 1)
        return;
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    D2MinionListStrc* pNext;
    for (D2MinionListStrc* pNode = pAiControl->pMinionList; pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        FreeMinion(pNode);
    }
    if (pUnit->dwUnitType != 1 || pUnit->id != nOwnerGUID)
    {
        D2AiControlStrc* pOwnerControl = AIGENERAL_GetAiControlFromUnit(sub_00000001403772D0(pGame, 1, nOwnerGUID));
        if (pOwnerControl && pOwnerControl->dwOwnerTypeEx != 1 && pOwnerControl->dwOwnerGUIDEx != nOwnerGUID)
        {
            AIGENERAL_SetOwnerData(pGame, pUnit, -1, 1, 0, 0);
            return;
        }
    }
    AIGENERAL_SetOwnerData(pGame, pUnit, nOwnerGUID, 1, bSetFlag1, bSetFlag2);
    pAiControl->pMinionList = pMinionList;
}
