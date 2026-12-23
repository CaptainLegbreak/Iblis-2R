#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
    char _unk0x107[0x170 - 0x107];
    unsigned int dwGameFrame;               // 0x170
};

struct D2AiControlStrc
{
    char _unk0x00[0x38];
    unsigned short nAiFlags;                  // 0x38
    char _unk0x3A[0x3C - 0x3A];
    unsigned int dwOwnerGUID;               // 0x3C
    int dwOwnerType;                        // 0x40
    char _unk0x44[0x60 - 0x44];
    D2GameStrc* pGame;                      // 0x60
    unsigned int dwOwnerGUIDEx;            // 0x68
    int dwOwnerTypeEx;                   // 0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x20];
    unsigned char nMonUmod[10];             // 0x20
    char _unk0x2A[0x38 - 0x2A];
    D2AiControlStrc* pAiControl;            // 0x38
    char _unk0x40[0x48 - 0x40];
    int nOwnerUnitId;                           // 0x48
    int nOwnerKind;                           // 0x4C
};

struct D2EventTimerStrc
{
    unsigned char nEventType;               // 0x00
    char _unk0x01[0x38 - 0x01];
    D2EventTimerStrc* pNext;                // 0x38
};

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int dwFlags;                            // 0x1C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x124 - 0x90];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;                 // 0x128
    char _unk0x12C[0x148 - 0x12C];
    D2EventTimerStrc* pLinkedUnits;              // 0x148
    char _unk0x150[0x1BD - 0x150];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x00[0x194];
    int dwCalc2;                            // 0x194
};

struct Record_1401B75D0
{
    char _unk0x00[0x12];
    unsigned char nStateFlags;              // 0x12
};

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
typedef void (*UMODINITFUNCTION)(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique);

extern UMODINITFUNCTION g_00000001419F2A50[];   // 0x00000001419F2A50
// iblis: differs the same object, seen through the types this unit names
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
void sub_0000000140335020(D2GameStrc* pGame, D2EventTimerStrc* pTimer);   // 0x0000000140335020
// iblis: differs the same object, seen through the types this unit names
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, unsigned int nExpireFrame, void* pCallback, int nCustomId, int nCustomParam, int nFlags);   // 0x0000000140336310
void sub_0000000140379F40(D2UnitStrc* pUnit, unsigned char nAlignment, int bUpdate);   // 0x0000000140379F40
// iblis: differs the original passes the alignment as a byte here (mov dl, 2)
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    int nUnitType = 6;
    if (pUnit)
    {
        nUnitType = pUnit->dwUnitType;
    }
    return nUnitType;
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
    {
        return nullptr;
    }
    return pUnit->pMonsterData->pAiControl;
}

inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nOwnerId, int nOwnerType, int bFlag1, int bFlag2)
{
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        if (bFlag1)
        {
            pAiControl->nAiFlags |= 1;
        }
        else
        {
            pAiControl->nAiFlags &= ~1;
        }
        if (bFlag2)
        {
            pAiControl->nAiFlags |= 2;
        }
        else
        {
            pAiControl->nAiFlags &= ~2;
        }
        pAiControl->dwOwnerGUIDEx = nOwnerId;
        pAiControl->dwOwnerTypeEx = nOwnerType;
        pAiControl->pGame = pGame;
    }
}

inline void AIUTIL_SetOwnerGUIDAndType(D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        if (pOwner)
        {
            pAiControl->dwOwnerGUID = pOwner->dwUnitId;
            pAiControl->dwOwnerType = pOwner->dwUnitType;
        }
        else
        {
            pAiControl->dwOwnerGUID = 0xFFFFFFFF;
            pAiControl->dwOwnerType = 1;
        }
    }
}

inline void D2GAME_EVENTS_Delete(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType)
{
    if (!pUnit)
    {
        return;
    }

    D2EventTimerStrc* pEventTimer = pUnit->pLinkedUnits;
    while (pEventTimer)
    {
        D2EventTimerStrc* pNextTimer = pEventTimer->pNext;
        if (pEventTimer->nEventType == nEventType)
        {
            sub_0000000140335020(pGame, pEventTimer);
        }
        pEventTimer = pNextTimer;
    }
}

inline void MONSTERAI_ClearTargetOverride(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
    {
        D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
        if (pMonsterData)
        {
            pMonsterData->nOwnerUnitId = 0;
            pMonsterData->nOwnerKind = 0;
        }
    }
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

__forceinline unsigned int* STATLIST_GetStateBits(D2StatListStrc* pStatList)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xB30);
}

// The body of 0x000000014029D1C0 for a state that is turned on.
__forceinline void STATES_ToggleStateOn(D2UnitStrc* pUnit, int nState)
{
    if (nState >= DATATBLS_GetDataTables(UNITS_GetDataSet(pUnit))->nStatesTxtRecordCount)
    {
        return;
    }
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
    {
        const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
        const unsigned int nMask = 1u << (nState & 31);
        const unsigned int nOld = STATLIST_GetStateBits(pStatList)[nIndex];
        STATLIST_GetStateBits(pStatList)[nIndex] = nMask | nOld;
        if (!(nOld & nMask))
        {
            const unsigned char nVersion = pUnit->nDataSet;
            const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
            STATLIST_GetStateBits(pStatList)[nOffset + nIndex] |= nMask;
            Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState);
            if (pRecord && (pRecord->nStateFlags & 2))
            {
                pUnit->secondaryFlags |= 8;
            }
        }
    }
    sub_00000001402AA2B0(pUnit);
}

inline unsigned char* MONSTERUNIQUE_GetUMods(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
    {
        return nullptr;
    }
    return pMonsterData->nMonUmod;
}

inline void D2GAME_BOSSES_AssignUMod(D2UnitStrc* pUnit, unsigned char nUMod, int bUnique)
{
    if (pUnit->dwUnitType != 1)
    {
        return;
    }

    unsigned char* pUMods = MONSTERUNIQUE_GetUMods(pUnit);
    if (!pUMods)
    {
        return;
    }

    unsigned char* pUMod = pUMods;
    for (int i = 0; i < 9; ++pUMod, ++i)
    {
        if (!*pUMod)
        {
            pUMods[i] = nUMod;
            if (g_00000001419F2A50[nUMod])
            {
                g_00000001419F2A50[nUMod](pUnit, nUMod, bUnique);
            }
            return;
        }
    }
}

// Makes a revived monster its new owner's: owner, alignment, state, a first thought, and the time after which it dies.
// After Iblis-Codex's SKILLS_InitializeRevivedMonster.
// 0x000000014045F050
void SKILLS_InitializeRevivedMonster(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pMonster, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(pGame->nDataSet, nSkillId);
    if (nSkillId)
    {
        AIGENERAL_SetOwnerData(pGame, pMonster, !pUnit ? 0xFFFFFFFF : pUnit->dwUnitId, !pUnit ? 6 : pUnit->dwUnitType, 0, 0);
        AIUTIL_SetOwnerGUIDAndType(pMonster, pUnit);
        D2GAME_EVENTS_Delete(pGame, pMonster, 2);
        Event(pGame, pMonster, 2, pGame->dwGameFrame + 15, nullptr, 0, 0, 0);
        sub_0000000140379F40(pMonster, 2, 0);
        MONSTERAI_ClearTargetOverride(pMonster);

        if (pMonster)
        {
            pMonster->dwFlags |= 0x80000000;
        }

        STATES_ToggleStateOn(pMonster, 0x60);

        const int nDuration = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc2, nSkillId, nSkillLevel);
        if (nDuration > 0)
        {
            D2GAME_BOSSES_AssignUMod(pMonster, 0x15, 0);
            Event(pGame, pMonster, 7, nDuration + pGame->dwGameFrame, nullptr, 0x15, 0, 0);
        }
    }
}
