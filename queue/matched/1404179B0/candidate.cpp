#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct AiControl_14040FEA0;
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    AiControl_14040FEA0* pAiControl;        // 0x38
};
struct UnitEvent
{
    unsigned char type;               // 0x00
    char unk0x01[0x17];
    int nSkillId;                           // 0x18
    char unk0x1C[0x1C];
    UnitEvent* next;                       // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x10C];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x20];
    UnitEvent* pLinkedUnits;                     // 0x148
    char unk0x150[0x6D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_1400670E0
{
    char unk0x00[0x32];
    short nBaseId;                          // 0x32
};
struct D2DataTablesStrc
{
    char unk0x000[0xF60];
    int nMonsterCount;                      // 0xF98
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
struct Unit;
struct Owner;
void sub_000000014023A1B0(Unit* pUnit, Owner* pOwner);   // 0x000000014023A1B0
int sub_000000014023A4B0(D2UnitStrc* pUnit);   // 0x000000014023A4B0
void Kill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x000000014034E540
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
struct Game_1404525D0;
struct Unit_1404525D0;
struct D2AiControlStrc;
void sub_00000001403F5EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nState);   // 0x00000001403F5EB0

__forceinline int MONSTERS_GetBaseId(D2UnitStrc* pUnit)
{
    int nId = pUnit->dwClassId;
    Record_1400670E0* pRecord = sub_00000001400670E0(pUnit->nItemsTxtVersion, nId);
    if (pRecord)
        return pRecord->nBaseId;
    return nId;
}

__forceinline short MONSTERS_CheckId(unsigned char nVersion, int nId)
{
    if (nId < 0 || nId >= DATATBLS_GetDataTables(nVersion)->nMonsterCount)
        return -1;
    return nId;
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

__forceinline short MONSTERS_GetTypeId(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1)
    {
        int nId = MONSTERS_GetBaseId(pUnit);
        if (!(nId < 0 || nId >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->nMonsterCount))
            return nId;
    }
    return -1;
}

inline AiControl_14040FEA0* AIGENERAL_GetAiControl(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) != 1)
        return nullptr;
    D2MonsterDataStrc* pData = pUnit->pMonsterData;
    return pData ? pData->pAiControl : nullptr;
}

inline void EVENT_RemoveSkillEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId)
{
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* next = pEvent->next;
        if (pEvent->type == 5 && (!nSkillId || pEvent->nSkillId == nSkillId))
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = next;
    }
}

// Lets a possessed monster go: the state and the owner go, a weak one dies, and any other thinks for itself again.
// 0x00000001404179B0
void sub_00000001404179B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId)
{
    if (!pUnit)
        return;
    if (!pTarget || pUnit->dwUnitType != 1)
        return;
    if (MONSTERS_CheckId(pGame->nItemsTxtVersion, MONSTERS_GetBaseId(pUnit)) != 492)
        return;
    switch (MONSTERS_GetTypeId(pGame, pTarget))
    {
    case 435:
    case 441:
        sub_00000001402554A0(pUnit, 143, 0);
        sub_000000014023A1B0(reinterpret_cast<Unit*>(pUnit), nullptr);
        sub_000000014023A1B0(reinterpret_cast<Unit*>(pTarget), nullptr);
        if (sub_000000014023A4B0(pUnit) < 10)
        {
            Kill((D2GameStrc*)(reinterpret_cast<void*>(pGame)), (D2UnitStrc*)(reinterpret_cast<void*>(pUnit)), 0, 1);
            return;
        }
        pUnit->dwFlags |= 0xE;
        EVENT_RemoveSkillEvents(pGame, pUnit, nSkillId);
        sub_00000001403F5EB0((D2GameStrc*)(reinterpret_cast<Game_1404525D0*>(pGame)), (D2UnitStrc*)(reinterpret_cast<Unit_1404525D0*>(pUnit)), reinterpret_cast<D2AiControlStrc*>(AIGENERAL_GetAiControl(pUnit)), 0);
        break;
    }
}
