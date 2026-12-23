// argument 1 of sub_00000001403399D0 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
struct D2GameStrc;
struct D2UnitStrc;
struct AiCommand
{
    int unk0x00;
    int unk0x04;
    int unk0x08;
    int unk0x0C;
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    void* unk0x20;                          // 0x20
};
struct D2AiControlStrc
{
    char unk0x00[0x50];
    AiCommand* pCommands;             // 0x50
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    char unk0x40[0x30];
    int nState;                           // 0x70
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0xC];
    D2MonsterDataStrc* pMonsterData;        // 0x10
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x18];
    int nTargetDistance;                    // 0x20
};

// A bound call kept in the callable: the function, and the arguments that stand for its parameters.
struct Placeholder
{
};
struct BoundArgs
{
    bool* pbFound;
    Placeholder tUnit;
};
typedef void (*MinionCallback)(D2UnitStrc* pUnit, bool* pbFound);
extern void* const g_0000000141732CA8[];   // 0x0000000141732CA8

struct MinionBind
{
    MinionCallback pfFunction;              // 0x00
    BoundArgs tArgs;                        // 0x08
};
struct MinionFunction
{
    void* const* pVTable;                   // 0x00
    MinionBind tBind;                       // 0x08
    void* pUnused;                          // 0x20

    MinionFunction(const MinionBind& tFrom)
    {
        tBind.pfFunction = tFrom.pfFunction;
        tBind.tArgs = tFrom.tArgs;
        pVTable = g_0000000141732CA8;
    }
};

struct D2UnknownStrc;
void sub_00000001404B30F0(D2UnknownStrc* pUnit, bool* pbFound);   // 0x00000001404B30F0
void sub_0000000140339F30(D2UnitStrc* pUnit, MinionFunction* pFunction);   // 0x0000000140339F30
void sub_00000001403399D0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiCommand* pCommand);   // 0x00000001403399D0
void sub_0000000140339C50(D2UnitStrc* pUnit);   // 0x0000000140339C50
void sub_0000000140441530(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc* pAiControl, int nAiState);   // 0x0000000140441530
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0

inline int UNITS_GetUnitType(const D2UnitStrc* pUnit)
{
    int nUnitType = 6;
    if (pUnit)
        nUnitType = pUnit->dwUnitType;
    return nUnitType;
}
inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}
inline AiCommand* AIGENERAL_GetCurrentAiCommand(D2UnitStrc* pUnit)
{
    if (UNITS_GetUnitType(pUnit) == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        if (pAiControl)
            return pAiControl->pCommands;
    }
    return nullptr;
}

inline D2MonsterDataStrc* UNITS_GetMonsterData(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}
inline bool MONSTERS_IsKind(D2UnitStrc* pUnit)
{
    D2MonsterDataStrc* pMonsterData = UNITS_GetMonsterData(pUnit);
    if (!pMonsterData)
        return false;
    const int nKind = pMonsterData->nState;
    return nKind == 3 || nKind == 19;
}
inline void AIGENERAL_FindMinion(D2UnitStrc* pUnit, bool& bFound)
{
    MinionBind tBind;
    tBind.pfFunction = reinterpret_cast<void(*)(D2UnitStrc*, bool*)>(sub_00000001404B30F0);
    tBind.tArgs.pbFound = &bFound;
    MinionFunction tFunction(tBind);
    sub_0000000140339F30(pUnit, &tFunction);
}
inline void AIGENERAL_SetCommand6(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    AiCommand tCommand;
    tCommand.nCommand = 6;
    sub_00000001403399D0(nullptr, pUnit, &tCommand);
}

// 0x0000000140483E10
void sub_0000000140483E10(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nTargetDistance = pAiTickParam->nTargetDistance;
    AiCommand* pCommands = AIGENERAL_GetCurrentAiCommand(pUnit);
    if (pCommands && pCommands->nCommand == 6)
    {
        sub_0000000140339C50(pUnit);
        sub_0000000140441530(pGame, pUnit, pAiTickParam->pAiControl, 0);
        sub_000000014042C5B0(pGame, pUnit, 10);
        return;
    }
    bool bFound = false;
    AIGENERAL_FindMinion(pUnit, bFound);
    if (MONSTERS_IsKind(pUnit) || bFound || nTargetDistance < 20)
    {
        AIGENERAL_SetCommand6(pGame, pUnit);
        sub_0000000140339C50(pUnit);
        sub_0000000140441530(pGame, pUnit, pAiTickParam->pAiControl, 0);
    }
    sub_000000014042C5B0(pGame, pUnit, 10);
}
