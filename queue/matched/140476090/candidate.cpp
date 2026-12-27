struct D2GameStrc;
struct D2UnitStrc;
// What a command asks for.
struct AiCommandParams
{
    int nCommand;                           // 0x00
    int nTargetType;                        // 0x04
    int y;                                  // 0x08
    int nKind;                              // 0x0C
    void* unk0x20;                          // 0x10
};
struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrevious;                   // 0x08
    AiCommandParams tParams;                // 0x10
    void* unk0x28;                          // 0x28
};
struct D2AiControlStrc
{
    char unk0x00[0x50];
    AiCommand* pCommands;                   // 0x50
    char unk0x58[0x60 - 0x58];
    D2GameStrc* pGame;                      // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x30];
    D2AiControlStrc* pAiControl;            // 0x30
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nGameX;                             // 0x10
    int nGameY;                             // 0x14
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x38 - 0x01];
    UnitEvent* pNext;                       // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x38 - 0x18];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x038
        D2DynamicPathStrc* pDynamicPath;    // 0x038
    };
    char unk0x40[0xE8 - 0x40];
    int nOwnerType;                         // 0x0E8
    int nOwnerId;                           // 0x0EC
    char unk0xF0[0x124 - 0xF0];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    UnitEvent* pLinkedUnits;                // 0x148
};
struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
};

D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
AiCommand* sub_00000001402EEE00(void* pGame, D2UnitStrc* pUnit);   // 0x00000001402EEE00
// iblis: differs the same function, seen through the types this unit names
void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int n5, int n6, int n7);   // 0x00000001402EC310
void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x000000014034E540
void sub_00000001403D47E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001403D47E0
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
__declspec(noalias) void* sub_0000000140473600(void*, void*, void*, void*);   // 0x0000000140473600
int sub_00000001404740B0(void*, void*, void*, void*, int, int, void*);   // 0x00000001404740B0
void sub_0000000140475060(void*, void*, void*, void*, int, void*);   // 0x0000000140475060

static __forceinline int UnitGetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

static __forceinline int UnitIsDead(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 1;
    if (pUnit->dwFlagEx & 0x10000)
        return 1;
    switch (pUnit->dwUnitType)
    {
    case 1:
        switch (pUnit->mode)
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch (pUnit->mode)
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return 1;
    return 0;
}

static __forceinline int UnitGetGameX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nGameX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static __forceinline int UnitGetGameY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nGameY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

static __forceinline D2AiControlStrc* MONSTER_GetAiControl(D2UnitStrc* pUnit)
{
    if (!pUnit || UnitGetType(pUnit) != 1)
        return nullptr;
    if (!pUnit->pMonsterData)
        return nullptr;
    return pUnit->pMonsterData->pAiControl;
}

static __forceinline D2UnitStrc* AI_GetOwnerEx(D2UnitStrc* pUnit)
{
    D2AiControlStrc* pAiControl = MONSTER_GetAiControl(pUnit);
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->dwOwnerTypeEx, pAiControl->dwOwnerGUIDEx);
}

static __forceinline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

static __forceinline void AI_SetCurrentCommand(D2UnitStrc* pUnit, AiCommand* pCommand)
{
    D2AiControlStrc* pAiControl = MONSTER_GetAiControl(pUnit);
    if (!pAiControl)
        return;
    pAiControl->pCommands = pCommand;
}

static __forceinline void AI_AddCommand(D2GameStrc* pGame, D2UnitStrc* pUnit, const AiCommand* pSource)
{
    AiCommand* pCommand = sub_00000001402EEE00(pGame, pUnit);
    pCommand->tParams = pSource->tParams;
    AI_SetCurrentCommand(pUnit, pCommand);
}

static __forceinline AiCommand* AI_FindCommand(D2UnitStrc* pUnit, int nCommand)
{
    D2AiControlStrc* pAiControl = MONSTER_GetAiControl(pUnit);
    if (!pAiControl)
        return nullptr;
    AiCommand* pFirst = pAiControl->pCommands;
    if (!pFirst)
        return nullptr;
    AiCommand* pCommand = pFirst->pNext;
    while (pCommand->tParams.nCommand != nCommand && pCommand != pFirst)
        pCommand = pCommand->pNext;
    if (pCommand->tParams.nCommand != nCommand)
        pCommand = nullptr;
    return pCommand;
}

static __forceinline void EVENT_DeleteEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == nType)
            sub_00000001402EB5B0(pGame, pEvent);
        pEvent = pNext;
    }
}

static __forceinline void AI_SetThinkDelay(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    EVENT_DeleteEvents(pGame, pUnit, 2);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}

// The turn of a monster that belongs to another one: it dies with its owner, and otherwise fights on its owner's behalf.
// 0x0000000140476090
void sub_0000000140476090(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiControlStrc** ppAiControl)
{
    D2UnitStrc* pOwner = AI_GetOwnerEx(pUnit);
    if (pOwner && UnitIsDead(pOwner))
    {
        SUNITDMG_KillMonster(pGame, pUnit, nullptr, 1);
        return;
    }
    pOwner = SUNIT_GetOwner(pGame, pUnit);
    if (!pOwner || UnitIsDead(pOwner))
    {
        SUNITDMG_KillMonster(pGame, pUnit, nullptr, 1);
        return;
    }

    int nDistance = 0;
    int bCombat = 0;
    void* pTarget = sub_0000000140473600(pGame, pUnit, &nDistance, &bCombat);
    AiCommand* pCommand = AI_FindCommand(pUnit, 7);
    if (!pCommand)
    {
        AiCommand tCommand;
        tCommand.tParams.nCommand = 7;
        tCommand.tParams.nTargetType = UnitGetGameX(pUnit);
        tCommand.tParams.y = UnitGetGameY(pUnit);
        AI_AddCommand(pGame, pUnit, &tCommand);
        pCommand = AI_FindCommand(pUnit, 7);
    }

    D2AiControlStrc* pAiControl = *ppAiControl;
    int nAction = sub_00000001404740B0(pGame, pUnit, pAiControl, pTarget, nDistance, bCombat, pCommand);
    if (nAction == 7 || nAction == 9 || nAction == 14 || nAction == 15)
        nAction = 2;
    if (pTarget)
    {
        sub_0000000140475060(pGame, pUnit, pAiControl, pTarget, nAction, pCommand);
    }
    else
    {
        sub_00000001403D47E0(pGame, pUnit, 15);
        return;
    }
    AI_SetThinkDelay(pGame, pUnit, 25);
}
