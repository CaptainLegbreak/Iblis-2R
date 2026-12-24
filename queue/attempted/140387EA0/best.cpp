// MONSTERMODE_CleanupDeath: after Iblis-Codex's 1.14d body (Source/D2Game/MONSTER/MonsterMode.cpp), with D2R's
// inlined helpers (AIGENERAL_UpdateMinionList, MONSTERS_IsBoss, the state-mask checks, PATH_SetDirection).
#include "D2Assert.h"

struct D2HoverTextStrc;
struct D2DynamicPathStrc
{
    char _unk0x00[0x80];
    float fDirection;                       // 0x80
    float fNewDirection;                    // 0x84
};

struct D2AiControlStrc
{
    char _unk0x00[0x38];
    unsigned short nFlags;                  // 0x38
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};

struct D2MonStatsTxt
{
    char _unk0x00[0x3C];
    unsigned char nFlags3C;                 // 0x3C
};

struct D2MonStats2Txt
{
    char _unk0x00[0x06];
    unsigned char nFlags06;                 // 0x06
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char _unk0x40[0xF8 - 0x40];
    D2HoverTextStrc* pHoverText;            // 0xF8
    char _unk0x100[0x124 - 0x100];
    unsigned int dwFlags;                   // 0x124
    char _unk0x128[0x1BD - 0x128];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2DataTablesStrc
{
    char _unk0x00[0x310];
    const unsigned int* pStateMask310;      // 0x310
    const unsigned int* pStateMask318;      // 0x318
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

struct IAllocator_140387EA0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* pMemory);
};

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_00000001402EF640(D2UnitStrc* pUnit, D2AiControlStrc* pAiControl);   // 0x00000001402EF640
void sub_00000001402EF360(D2UnitStrc* pUnit);   // 0x00000001402EF360
D2MonStatsTxt* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403EAD50(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403EAD50
void sub_000000014020F580(D2UnitStrc* pUnit);   // 0x000000014020F580
void sub_0000000140255850(D2UnitStrc* pUnit, int bAll);   // 0x0000000140255850
int sub_0000000140255A00(D2UnitStrc* pUnit, const unsigned int* pStateMask);   // 0x0000000140255A00
D2MonStats2Txt* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
// iblis: differs the same object, seen through the types this unit names
void sub_00000001402C4460(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001402C4460
void sub_0000000140225930(D2UnitStrc* pUnit, int bKeep);   // 0x0000000140225930
// iblis: differs the same object, seen through the types this unit names
void sub_000000014035F340(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014035F340
// iblis: differs the same object, seen through the types this unit names

inline void CHAT_FreeHoverMsg(D2HoverTextStrc* pHoverMsg)
{
    sub_000000014075F1C0();
    reinterpret_cast<IAllocator_140387EA0*>((char*)&allocator)->Free(pHoverMsg);
}

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline void AIGENERAL_UpdateMinionList(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
    if (!(pAiControl->nFlags & 1))
        return;

    if (pAiControl->nFlags & 2)
        sub_00000001402EF640(pUnit, pAiControl);
    else
        sub_00000001402EF360(pUnit);
}

inline int MONSTERS_IsBoss(D2MonStatsTxt* pMonStatsTxtRecord, D2UnitStrc* pMonster)
{
    if (!pMonster || pMonster->dwUnitType != 1)
        return 0;

    if (!pMonStatsTxtRecord)
    {
        pMonStatsTxtRecord = sub_00000001400670E0(pMonster->nDataSet, pMonster->dwClassId);
        if (!pMonStatsTxtRecord)
            return 0;
    }
    return pMonStatsTxtRecord->nFlags3C & 0x40;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2DataTablesStrc* UNITS_GetDataTables(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit && pUnit->nDataSet >= 1 && pUnit->nDataSet <= 3);
    return g_aDataTables[pUnit->nDataSet].pDataTables;
}

inline int STATES_CheckStateMaskHideOnUnit(D2UnitStrc* pUnit)
{
    return sub_0000000140255A00(pUnit, UNITS_GetDataTables(pUnit)->pStateMask318);
}

inline int STATES_CheckStateMask310OnUnit(D2UnitStrc* pUnit)
{
    return sub_0000000140255A00(pUnit, UNITS_GetDataTables(pUnit)->pStateMask310);
}

inline int MONSTERREGION_CheckMonStats2Flag(unsigned char nVersion, int nClassId, unsigned char nMask)
{
    D2MonStats2Txt* pRecord = sub_0000000140067150(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags06 & nMask;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void PATH_SetDirection(D2DynamicPathStrc* pDynamicPath, unsigned char nDirection)
{
    if (pDynamicPath)
    {
        float fDirection = (unsigned char)(nDirection & 0x3F);
        pDynamicPath->fDirection = fDirection;
        pDynamicPath->fNewDirection = fDirection;
    }
}

// 0x0000000140387EA0
void MONSTERMODE_CleanupDeath(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDirection)
{
    if (pUnit && pUnit->pHoverText)
    {
        CHAT_FreeHoverMsg(pUnit->pHoverText);
        pUnit->pHoverText = nullptr;
        sub_0000000140262540(pUnit);
        pUnit->dwFlags |= 0x100;
    }

    AIGENERAL_UpdateMinionList(pUnit);
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    D2MonStatsTxt* pMonStatsTxtRecord = sub_00000001400670E0(pGame->nDataSet, (short)nClassId);
    sub_00000001403EAD50(pGame, pUnit);
    if (pUnit)
    {
        pUnit->dwFlags &= 0xFFFF7FF3;
    }

    sub_000000014020F580(pUnit);
    sub_0000000140255850(pUnit, MONSTERS_IsBoss(pMonStatsTxtRecord, pUnit));
    if ((STATES_CheckStateMaskHideOnUnit(pUnit) || STATES_CheckStateMask310OnUnit(pUnit)) && pUnit)
    {
        pUnit->dwFlags &= ~2;
    }

    if (MONSTERREGION_CheckMonStats2Flag(pGame->nDataSet, pUnit->dwClassId, 0x20))
    {
        sub_00000001402C4460(pGame, pUnit);
    }

    D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pUnit);
    if (!MONSTERREGION_CheckMonStats2Flag(pGame->nDataSet, pUnit->dwClassId, 8))
    {
        sub_0000000140225930(pUnit, 1);
    }

    PATH_SetDirection(pPath, nDirection);
    sub_000000014035F340(pGame, pUnit);
}
