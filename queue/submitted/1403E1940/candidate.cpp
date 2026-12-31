#include "D2Assert.h"
#include <new>
#include <cstring>

struct D2UnitStrc;
struct D2GameStrc;

struct AiPartyNode
{
    int dwId;                               // 0x00
    AiPartyNode* pNext;                     // 0x08

};
struct D2AiControlStrc
{
    char p00[0x38];
    unsigned short nFlags;                  // 0x38
    int dwOwnerGUID;                        // 0x3C
    int dwOwnerType;                        // 0x40
    char p44[0x1C];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
    AiPartyNode* pMinionList;                    // 0x70
};
struct D2MonsterDataStrc
{
    char p00[0x1A];
    unsigned short nTypeFlags;              // 0x1A
    char p1C[0x14];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

void* sub_00000001403E4640(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode, int nRings, short nFlags);   // 0x00000001403E4640
void sub_00000001403D79D0(D2UnitStrc* pSource, D2UnitStrc* pTarget, bool bUnused, bool bArg4);   // 0x00000001403D79D0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240

inline IAllocator_415AEB00* GetPool()
{
    sub_000000014075F1C0();
    return &allocator;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline D2MonsterDataStrc* MONSTERS_GetData(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 1)
        return nullptr;
    return pUnit->pMonsterData;
}

inline D2AiControlStrc* MONSTERS_GetAiControl(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return nullptr;
    return pData->pAiControl;

}

inline void MONSTERS_SetTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag, bool bSet)
{
    D2MonsterDataStrc* pData = MONSTERS_GetData(pUnit);
    if (!pData)
        return;
    if (bSet)
        pData->nTypeFlags |= nFlag;
    else
        pData->nTypeFlags &= ~nFlag;
}

inline void AICONTROL_SetFlag(D2AiControlStrc* pAiControl, unsigned short nFlag, int bSet)
{
    if (bSet)
        pAiControl->nFlags |= nFlag;
    else
        pAiControl->nFlags &= ~nFlag;
}

inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOwnerId, int nOwnerType, int bFlag1, int bFlag2)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return;
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    AICONTROL_SetFlag(pAiControl, 2, bFlag2);
    AICONTROL_SetFlag(pAiControl, 1, bFlag1);
    pAiControl->dwOwnerGUIDEx = nOwnerId;
    pAiControl->dwOwnerTypeEx = nOwnerType;
    pAiControl->pGame = pGame;
}

inline void AIGENERAL_AllocMinionList(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMinion)
{
    if (UNITS_GetUnitType(pOwner) != 1)
        return;
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pOwner);
    AiPartyNode* pNode = new (GetPool()->Alloc(sizeof(AiPartyNode), 16)) AiPartyNode();
    pNode->dwId = UNITS_GetUnitId(pMinion);
    if (pAiControl->pMinionList)
        pNode->pNext = pAiControl->pMinionList;
    pAiControl->pMinionList = pNode;
}

inline void AIUTIL_SetOwner(D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return;
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (pOwner)
    {
        pAiControl->dwOwnerGUID = UNITS_GetUnitId(pOwner);
        pAiControl->dwOwnerType = UNITS_GetUnitType(pOwner);
    }
    else
    {
        pAiControl->dwOwnerGUID = -1;
        pAiControl->dwOwnerType = 1;
    }
}

inline void MONSTERUNIQUE_SetMinionFlag(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return;
    if (STATLIST_GetUnitAlignment(pUnit) == 2)
        return;
    D2AiControlStrc* pAiControl = MONSTERS_GetAiControl(pUnit);
    if (pAiControl)
        AICONTROL_SetFlag(pAiControl, 8, 1);
}

// Spawns one more minion beside a unique monster and puts it in that monster's party.
// 0x00000001403E1940
bool sub_00000001403E1940(D2GameStrc* pGame, D2UnitStrc* pUnit, short nMonster)
{
    D2UnitStrc* pMinion = static_cast<D2UnitStrc*>(sub_00000001403E4640(pGame, pUnit, nMonster, 1, 3, 0xA48));
    if (pMinion)
    {
        // the third argument is never read and the link removed it; the Debug program passes false
        sub_00000001403D79D0(pUnit, pMinion, false, true);
        AIGENERAL_SetOwnerData(pGame, pMinion, UNITS_GetUnitId(pUnit), 1, 0, 0);
        AIGENERAL_AllocMinionList(pGame, pUnit, pMinion);
        AIUTIL_SetOwner(pMinion, pUnit);
        MONSTERS_SetTypeFlag(pMinion, 0x10, true);
        MONSTERS_SetTypeFlag(pMinion, 0x400, true);
        MONSTERUNIQUE_SetMinionFlag(pMinion);
    }
    return pMinion != nullptr;
}
