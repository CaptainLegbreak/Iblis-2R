// 0x00000001401A3850  Source/D2Client/Unit/Monster.cpp
// Based on Iblis-Codex MONSTER_FreeClientUnit (Source/D2Client/UNIT/Monster.cpp): frees a client monster's graphics,
// inventory, room links and light, path and skill-list light, then its monster data's +0x40 block (through
// CmnAccess.h's checked monster accessor). D2R clears the inventory pointer before freeing it.
#include "D2Assert.h"

struct D2InventoryStrc;
struct D2DrlgActStrc;
struct D2DynamicPathStrc;
struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x40];
    void* pUnk40;                                    // +0x40
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
    char _unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;                 // +0x38
    char _unk0x40[0x50];
    D2InventoryStrc* pInventory;                     // +0x90
};

extern D2DrlgActStrc* gpGlobal_007A0634;   // 0x0000000142A233B0

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
void sub_0000000140153010(D2UnitStrc* pUnit);   // 0x0000000140153010
void sub_0000000140099C40(D2UnitStrc* pUnit, int nArg);   // 0x0000000140099C40
void sub_0000000140388090(D2InventoryStrc* pInventory);   // 0x0000000140388090
void sub_0000000140343210(D2UnitStrc* pUnit);   // 0x0000000140343210
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_0000000140099E80(D2UnitStrc* pUnit);   // 0x0000000140099E80
void sub_0000000140342BB0(D2DynamicPathStrc* pPath);   // 0x0000000140342BB0
void UNITS_SetDynamicPath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath);   // 0x000000014034EAE0
void* sub_000000014033EE70(D2UnitStrc* pUnit, int a2);   // 0x000000014033EE70
void sub_00000001400E33F0(void* pLight);   // 0x00000001400E33F0
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0

inline D2MonsterDataStrc* CMNACCESS_GetMonsterDataUnchecked(D2UnitStrc* pUnit)
{
#line 208 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(UNITS_GetUnitType(pUnit) == 1);
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        return pUnit->pMonsterData;
    }

    return nullptr;
}

// 0x00000001401A3850
void MONSTER_FreeClientUnit(D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return;
    }

    sub_0000000140153010(pUnit);
    sub_0000000140099C40(pUnit, 1);
    D2InventoryStrc* pInventory = pUnit->pInventory;
    pUnit->pInventory = nullptr;
    if (pInventory)
    {
        sub_0000000140388090(pInventory);
    }

    if (gpGlobal_007A0634)
    {
        sub_0000000140343210(pUnit);
        UNITROOM_RemoveUnitFromRoom(pUnit);
        sub_0000000140099E80(pUnit);
    }

    sub_0000000140342BB0(pUnit->pDynamicPath);
    UNITS_SetDynamicPath(pUnit, nullptr);

    if (void* pLight = sub_000000014033EE70(pUnit, 0))
    {
        sub_00000001400E33F0(pLight);
    }

    D2MonsterDataStrc* pMonsterData = CMNACCESS_GetMonsterDataUnchecked(pUnit);
    if (pMonsterData && pMonsterData->pUnk40)
    {
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pMonsterData->pUnk40);
        pMonsterData->pUnk40 = nullptr;
    }
}
