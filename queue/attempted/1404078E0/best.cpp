#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1d0 - 0x107];
    void* a1D0[16];                         // 0x1d0
};
struct MinionNode
{
    void* pData;                            // 0x00
    MinionNode* pNext;                      // 0x08
};
struct D2DynamicPathStrc
{
    char p000[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2AiControlStrc
{
    char p000[0x38];
    unsigned short nAiFlags;                // 0x38
    char p03A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6c
};
struct D2MonsterDataStrc
{
    char p000[0x30];
    unsigned short nFlags30;                // 0x30
    char p032[6];
    D2AiControlStrc* pAiControl;            // 0x38
    char p040[0x34];
    int nField74;                           // 0x74
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xc];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char p018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p040[0x80];
    MinionNode* pListC0;                    // 0x0c0
    char p0C8[0x38];
    void* pSkills;                          // 0x100
    char p108[0x1c];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12c
};
struct D2DataTablesStrc
{
    char p000[0x2d0];
    int nStates;                            // 0x2d0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_1401B7560
{
    char p000[0x70];
    int dwAuraFilter;                       // 0x70
    short nAuraStat;                        // 0x74
    char p076[0xA];
    int dwAuraLenCalc;                      // 0x80
    int dwAuraRangeCalc;                    // 0x84
    char p088[0x18];
    short nState;                           // 0xa0
};

struct IAllocator_415AEB00;
struct AllocatorVtbl
{
    void* pSlot0;
    void* (*Alloc)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* aSlots10[2];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    AllocatorVtbl* pVtbl;
};
extern IAllocator_415AEB00 g_0000000141C1BEE0;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nSkill);   // 0x0000000140067390
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // iblis: differs this unit's own view of the types
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nId);   // 0x000000014032BC80
void sub_00000001402EF640(D2UnitStrc* pUnit);   // 0x00000001402EF640
void sub_00000001402EF360(D2UnitStrc* pUnit);   // 0x00000001402EF360
void sub_00000001402EF1F0(D2UnitStrc* pUnit);   // 0x00000001402EF1F0
int STATLIST_GetUnitAlignment(D2UnitStrc* pUnit);   // 0x000000014020F240
void QUESTS_ParseKill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker);   // 0x000000014031AEC0
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
bool sub_0000000140407170(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId);   // 0x0000000140407170
bool sub_00000001404072D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId, int nSkillLevel, int nOwnerGUID, unsigned char bFlag);   // 0x00000001404072D0

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
        return nullptr;
    D2UnitStrc* pTarget = pPath->pTargetUnit;
    return pTarget != pUnit ? pTarget : nullptr;
}

inline D2UnitStrc* GetOwner(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData && pUnit->pMonsterData->pAiControl)
    {
        D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
        if (pAiControl->pGame)
            return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
    }
    return nullptr;
}

inline void LeaveOwner(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = GetOwner(pUnit);
    if (pOwner && pOwner->dwUnitType == 1)
    {
        if (pOwner == pUnit)
            sub_00000001402EF360(pUnit);
        else
            sub_00000001402EF1F0(pUnit);
    }
}

inline void FreeMinionList(D2UnitStrc* pUnit)
{
    MinionNode* pNode = pUnit->pListC0;
    while (pNode)
    {
        MinionNode* pNext = pNode->pNext;
        sub_000000014075F1C0();
        g_0000000141C1BEE0.pVtbl->Free(&g_0000000141C1BEE0, pNode);
        pNode = pNext;
    }
    pUnit->pListC0 = nullptr;
}

// 0x00000001404078E0
int sub_00000001404078E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;
    if (pUnit)
        pUnit->dwFlagEx |= 0x40;
    D2UnitStrc* pTarget = GetTarget(pGame, pUnit);
    if (!pTarget)
        return 0;
    short nState = pSkillsTxt->nState;
    if (nState < 0)
        return 0;
    if (nState >= GetTables(pGame->nItemsTxtVersion)->nStates)
        return 0;
    if (!sub_0000000140407170(pGame, pUnit, pTarget, nSkillId))
        return 1;

    D2AiControlStrc* pControl = (pTarget->dwUnitType == 1 && pTarget->pMonsterData)
        ? pTarget->pMonsterData->pAiControl : nullptr;
    if (pControl->nAiFlags & 1)
    {
        if (pControl->nAiFlags & 2)
            sub_00000001402EF640(pTarget);
        else
            sub_00000001402EF360(pTarget);
    }

    int nIndex;
    if (pTarget->dwUnitType == 1 && pTarget->pMonsterData)
    {
        if (pTarget->pMonsterData->nFlags30 & 2)
            goto after_context;
        if (pTarget->pMonsterData)
            nIndex = pTarget->pMonsterData->nField74;
        else
            nIndex = 0;
    }
    else
        nIndex = 0;
    {
        void* pContext = pGame->a1D0[nIndex];
        if (!STATLIST_GetUnitAlignment(pTarget) && pContext)
            ++*(int*)((char*)pContext + 0x2dc);
    }
after_context:

    QUESTS_ParseKill(pGame, pTarget, pUnit);
    FreeMinionList(pTarget);
    LeaveOwner(pTarget);

    if (sub_00000001404072D0(pGame, pUnit, pTarget, nSkillId, nSkillLevel, pTarget->dwOwnerGUID, 1))
    {
        pTarget->dwFlagEx |= 0x800;
        if (pTarget->dwUnitType == 1 && pTarget->pMonsterData)
            pTarget->pMonsterData->nFlags30 |= 8;
        sub_0000000140262540(pTarget);
    }
    return 1;
}
