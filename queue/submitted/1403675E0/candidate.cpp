#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nVersion;                 // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x17];
    int nSkillId;                           // 0x18
    char p1C[0x1C];
    UnitEvent* pNext;                       // 0x38
};
struct D2SkillsTxt
{
    char p000[0x24];
    unsigned char nFlags[1];               // 0x024
    char p025[0x7B];
    short wAuraState;                       // 0x0A0
    char p0A2[0xDE];
    int nPerDelay;                          // 0x180
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    char p010[0x114];
    unsigned int nFlags;                   // 0x124
    unsigned int secondaryFlags;                  // 0x128
    int dwOwnerGUID;                            // 0x12C
    char p130[0x18];
    UnitEvent* pEvents;                     // 0x148
};
struct D2DataTablesStrc
{
    char p000[0x298];
    unsigned long long nStates;             // 0x298
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};

D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nSkillId);   // 0x0000000140067390
// iblis: differs the same object under the type this unit uses
int sub_000000014020E750(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E750
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nLevel);   // 0x000000014028D240
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
int sub_00000001403660C0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nLevel, int nArg5, int nArg6, int nArg7);   // 0x00000001403660C0
// iblis: differs the same object under the type this unit uses

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    (nVersion >= 1 && nVersion <= 3) || (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0);
    return g_aDataTables[nVersion].pDataTables;
}
inline int DATATBLS_GetNumStates(unsigned char nVersion)
{
    return (int)DATATBLS_GetDataTables(nVersion)->nStates;
}
inline UnitEvent* UNITS_GetEvents(D2UnitStrc* pUnit)
{
    if (!pUnit) return nullptr; return pUnit->pEvents;
}
inline void UNITS_SetFlagEx(D2UnitStrc* pUnit, unsigned int nFlag, int bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->secondaryFlags |= nFlag;
    else
        pUnit->secondaryFlags &= ~nFlag;
}
inline int UNITS_CheckFlag(D2UnitStrc* pUnit, unsigned int nFlag) { return pUnit ? pUnit->nFlags & nFlag : 0; }
inline int UNITS_CheckFlagEx(D2UnitStrc* pUnit, unsigned int nFlag) { return pUnit ? pUnit->secondaryFlags & nFlag : 0; }
inline int UNITS_GetUnitType(D2UnitStrc* pUnit) { if (!pUnit) return 6; return pUnit->dwUnitType; } 
inline int UNITS_GetMode(D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
inline int UNITS_GetCastId(D2UnitStrc* pUnit) { return pUnit ? pUnit->dwOwnerGUID : -1; }
inline void UNITS_SetCastId(D2UnitStrc* pUnit, int dwOwnerGUID)
{
    if (!pUnit)
        return;
    pUnit->dwOwnerGUID = dwOwnerGUID;
}
inline int UNITS_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (UNITS_CheckFlag(pUnit, 0x10000))
        return 1;
    switch (UNITS_GetUnitType(pUnit))
    {
    case 1:
    {
        int nMode = UNITS_GetMode(pUnit);
        return nMode == 0 || nMode == 12;
    }
    case 0:
    {
        int nMode = UNITS_GetMode(pUnit);
        return nMode == 0 || nMode == 17;
    }
    }
    if (UNITS_CheckFlagEx(pUnit, 0x4000000))
        return 1;
    return 0;
}
inline void EVENT_DeleteTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, int nArg0)
{
    UnitEvent* pEvent = UNITS_GetEvents(pUnit);
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType && (!nArg0 || pEvent->nSkillId == nArg0))
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}
inline int SKILLS_GetNextPeriodicFrame(D2GameStrc* pGame, D2UnitStrc* pUnit, D2SkillsTxt* pSkill, int nSkillId, int nLevel)
{
    int nDelay = sub_000000014028D240(pGame->nVersion, pUnit, pSkill->nPerDelay, nSkillId, nLevel);
    nDelay = nDelay > 5 ? nDelay : 5;
    return (pGame->dwGameFrame + nDelay - 1) / nDelay * nDelay + 1;
}
inline int SKILLS_ScheduleNextPeriodic(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg0, int nSkillId, int nLevel, int dwOwnerGUID)
{
    D2SkillsTxt* pSkill = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkill)
        return 0;
    if (!(pSkill->nFlags[0] & g_dwBitMasks[6]) && !(pSkill->nFlags[0] & g_dwBitMasks[5]))
        return 0;
    int nFrame = SKILLS_GetNextPeriodicFrame(pGame, pUnit, pSkill, nSkillId, nLevel);
    EVENT_DeleteTimer(pGame, pUnit, 9, nArg0);
    EVENT_ScheduleTimer(pGame, pUnit, 9, nFrame, nullptr, nArg0, nSkillId, dwOwnerGUID);
    return 1;
}

// 0x00000001403675E0
void sub_00000001403675E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg0, int nSkillId, int dwOwnerGUID)
{
    D2SkillsTxt* pSkill = sub_0000000140067390(pGame->nVersion, nSkillId);
    if (!pSkill || pSkill->wAuraState < 0 || pSkill->wAuraState >= DATATBLS_GetNumStates(pGame->nVersion))
    {
        EVENT_DeleteTimer(pGame, pUnit, 9, nArg0);
        return;
    }
    if (UNITS_IsDead(pUnit))
    {
        EVENT_DeleteTimer(pGame, pUnit, 9, nArg0);
        return;
    }
    int nLevel = sub_000000014020E750(pUnit, 151, nSkillId);
    if (nLevel <= 0)
    {
        EVENT_DeleteTimer(pGame, pUnit, 9, nArg0);
        return;
    }
    int nOldCastId = UNITS_GetCastId(pUnit);
    UNITS_SetCastId(pUnit, dwOwnerGUID);
    UNITS_SetFlagEx(pUnit, 0x20000000, 1);
    sub_00000001403660C0(pGame, pUnit, nSkillId, nLevel, 1, 1, 0);
    UNITS_SetFlagEx(pUnit, 0x20000000, 0);
    SKILLS_ScheduleNextPeriodic(pGame, pUnit, nArg0, nSkillId, nLevel, dwOwnerGUID);
    UNITS_SetCastId(pUnit, nOldCastId);
}
