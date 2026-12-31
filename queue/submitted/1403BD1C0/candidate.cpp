// Puts the Terror state (skill 0x4D, state 0x38) on a unit: nothing for a dead unit or one that may not get it now
// (0x14023D130); otherwise the curse is recorded, the caster becomes the target unit, the monster's AI switches to
// state 11, its waiting AI events are removed and the next AI turn is set one frame on.
struct Game
{
    char a000[0x170];
    int nFrame;                             // 0x170
};
struct MonsterData_1403BD1C0
{
    char a00[0x30];
    void* pOwnerData;                       // 0x30
};
struct EventNode_1403BD1C0
{
    unsigned char nType;                    // 0x00
    char a01[0x17];
    int n18;
    char a1C[0x1C];
    EventNode_1403BD1C0* pNext;             // 0x38
};
struct Unit
{
    int type, cls, id, mode;
    MonsterData_1403BD1C0* pMonsterData;    // 0x10
    char a18[0x10C];
    unsigned flags, secondaryFlags;                // 0x124, 0x128
    char a12C[0x1C];
    EventNode_1403BD1C0* events;           // 0x148
};
inline int UNITS_IsDead(Unit* pUnit)
{
    if (pUnit->flags & 0x10000)
        return true;
    switch (pUnit->type)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0x0C;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return 1;
        return 0;
    }
 }

inline void* MonsterOwner_1403BD1C0(Unit* pUnit)
{
    if (pUnit->type != 1)
        return nullptr;
    MonsterData_1403BD1C0* pData = pUnit->pMonsterData;
    return pData ? pData->pOwnerData : nullptr;


}
struct D2StatListStrc;
struct D2CurseStrc
{
    Unit* pUnit;                            // 0x00
    Unit* pTarget;                          // 0x08
    int nSkill;                             // 0x10
    int nSkillLevel;                        // 0x14
    int nDuration;                          // 0x18
    int nStat;                              // 0x1C
    int nStatValue;                         // 0x20
    int nState;                             // 0x24
    void* pStateRemoveCallback;             // 0x28
};

bool sub_000000014023D130(Unit* pUnit, bool p1, bool p2, bool p3, bool p4);   // 0x000000014023D130
D2StatListStrc* sub_0000000140363230(D2CurseStrc* pCurse);   // 0x0000000140363230
void sub_0000000140237D10(Unit* pUnit, Unit* pTarget);   // 0x0000000140237D10
// iblis: differs the same object, seen through the types this unit names
void sub_00000001403F5EB0(Game* pGame, Unit* pUnit, void* pParams, int nParam);   // 0x00000001403F5EB0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001402EB5B0(Game* pGame, EventNode_1403BD1C0* pNode);   // 0x00000001402EB5B0
// iblis: differs the same object, seen through the types this unit names
void EVENT_ScheduleTimer(Game* pGame, Unit* pUnit, int nMode, int nFrame, void* pArg, int n5, int n6, int n7);   // 0x00000001402EC000
// iblis: differs the same object, seen through the types this unit names

inline EventNode_1403BD1C0* GetEvents(Unit* pUnit)
{
    return pUnit->events;
}
inline void Free1(Game* pGame, Unit* pUnit, int nType)
{
    EventNode_1403BD1C0* pNode = GetEvents(pUnit);
    while (pNode)
    {
        EventNode_1403BD1C0* pNext = pNode->pNext;
        if (pNode->nType == nType)
            sub_00000001402EB5B0(pGame, pNode);
        pNode = pNext;
    }
}
inline void Free2(Game* pGame, Unit* pUnit, int nType)
{
    EventNode_1403BD1C0* pNext;
    for (EventNode_1403BD1C0* pNode = GetEvents(pUnit); pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        if (pNode->nType == nType)
            sub_00000001402EB5B0(pGame, pNode);
    }
}
inline void Free1(Game* pGame, Unit* pUnit, int nType, int nArg)
{
    EventNode_1403BD1C0* pNode = GetEvents(pUnit);
    while (pNode)
    {
        EventNode_1403BD1C0* pNext = pNode->pNext;
        if (pNode->nType == nType && (nArg == 0 || pNode->n18 == nArg))
            sub_00000001402EB5B0(pGame, pNode);
        pNode = pNext;
    }
}
inline void Free2(Game* pGame, Unit* pUnit, int nType, int nArg)
{
    EventNode_1403BD1C0* pNext;
    for (EventNode_1403BD1C0* pNode = GetEvents(pUnit); pNode; pNode = pNext)
    {
        pNext = pNode->pNext;
        if (pNode->nType == nType && (nArg == 0 || pNode->n18 == nArg))
            sub_00000001402EB5B0(pGame, pNode);
    }
}
// Holds the event after the current one, because the current one may be freed on the way.
struct EventCursor_1403BD1C0
{
    EventNode_1403BD1C0* pNext;
};
inline void EVENT_DeleteEvents(Game* pGame, Unit* pUnit, int nType)
{
    EventCursor_1403BD1C0 tCursor;
    for (EventNode_1403BD1C0* pNode = GetEvents(pUnit); pNode; pNode = tCursor.pNext)
    {
        tCursor.pNext = pNode->pNext;
        if (pNode->nType == nType)
            sub_00000001402EB5B0(pGame, pNode);
    }
}
// 0x00000001403BD1C0
void sub_00000001403BD1C0(Game* pGame, Unit* pAttacker, Unit* pUnit, int nUnused, int nUnused2, int nParam)
{
    if (!pUnit || UNITS_IsDead(pUnit))
        return;
    if (!sub_000000014023D130(pUnit, false, true, true, true))
        return;
    D2CurseStrc tCurse;
    tCurse.nStatValue = 0;
    tCurse.pStateRemoveCallback = nullptr;
    tCurse.pUnit = pAttacker;
    tCurse.pTarget = pUnit;
    tCurse.nSkillLevel = 1;
    tCurse.nDuration = nParam;
    tCurse.nStat = -1;
    tCurse.nSkill = 0x4D;
    tCurse.nState = 0x38;
    sub_0000000140363230(&tCurse);
    sub_0000000140237D10(pUnit, pAttacker);
    sub_00000001403F5EB0(pGame, pUnit, MonsterOwner_1403BD1C0(pUnit), 0xB);
    EVENT_DeleteEvents(pGame, pUnit, 2);
    EVENT_ScheduleTimer(pGame, pUnit, 2, pGame->nFrame + 1, nullptr, 0, 0, 0);
}
