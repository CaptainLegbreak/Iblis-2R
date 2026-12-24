#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
};
struct D2DynamicPathStrc
{
    char p00[0x70];
    D2UnitStrc* pTargetUnit;                // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                         // 0x00C
    char p10[0x28];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char p40[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p90[0x94];
    unsigned int dwFlagEx;                   // 0x124
    unsigned int secondaryFlags;                  // 0x128
    char p12C[0x91];
    unsigned char tableIndex;               // 0x1BD
};
struct Tables_140389B50
{
    char p00[0x298];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    Tables_140389B50* pDataTables;
    void* unused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct ModeChange
{
    int nMode;                              // 0x00
    D2UnitStrc* pUnit;                      // 0x08
    D2UnitStrc* target;                     // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short unk22;                   // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short unk2A;                   // 0x2A
};
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x000000014038CB80
void sub_000000014038C1C0(D2UnitStrc* pUnit, int nMode);   // 0x000000014038C1C0
// iblis: differs the definition only names the fields it reads in its own unit view
void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nArg);   // 0x000000014038C4A0
void sub_00000001403F6E40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg3, int nArg4, int nArg5);   // 0x00000001403F6E40

__forceinline Tables_140389B50* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xAF0);
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default: return 0;
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->tableIndex)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (pStats && pStats->nFlags < 0)
                return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        break;
    }
    return 0;
}

inline int IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit) return 1;
    switch (static_cast<unsigned int>(pUnit->dwUnitType))
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 17;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 12;
    default:
        return (pUnit->secondaryFlags & 0x4000000) != 0;
    }
}

inline int GetMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->mode : 0;
}

inline D2UnitStrc* GetPathTarget(D2DynamicPathStrc* pPath) { if (!pPath) return nullptr; return pPath->pTargetUnit; }
inline D2UnitStrc* GetTarget(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014032D070(pGame, pUnit);
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    D2UnitStrc* pTarget = GetPathTarget(pPath);
    return pTarget != pUnit ? pTarget : nullptr;
}

// Gives a unit its neutral mode with its current target, then runs the unit's neutral handler, unless the unit is
// alive and frozen (state 1).
// 0x0000000140389B50
void sub_0000000140389B50(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    sub_000000014038C1C0(pUnit, GetMode(pUnit));
    ModeChange tChange;
    sub_000000014038CB80(pUnit, 8, &tChange);
    tChange.target = GetTarget(pGame, pUnit);
    sub_000000014038C4A0(pGame, &tChange, 1);
    if (CheckState(pUnit, 1) && !(pUnit->dwFlagEx & 0x10000) && !IsDead(pUnit))
        return;
    sub_00000001403F6E40(pGame, pUnit, 0, 0, 0);
}
