// Kills a unit for an attacker: nothing for a dead unit or one that may not die now (0x14023D130); otherwise posts
// the death event (kind 0x4D), records the killer, lets the AI react (0x1403F5EB0 with the monster's owner data),
// runs the unit's type-2 event nodes and starts the death animation event one frame on.
struct Game
{
    char a000[0x170];
    int nFrame;                             // 0x170
};
struct MonsterData_1403BD1C0
{
    char a00[0x38];
    void* pOwnerData;                       // 0x38
};
struct EventNode_1403BD1C0
{
    unsigned char nType;                    // 0x00
    char a01[0x37];
    EventNode_1403BD1C0* pNext;             // 0x38
};
struct Unit
{
    int type, cls, id, mode;
    MonsterData_1403BD1C0* pMonsterData;    // 0x10
    char a18[0x10C];
    unsigned flags, flagsEx;                // 0x124, 0x128
    char a12C[0x1C];
    EventNode_1403BD1C0* pEvents;           // 0x148
};
static inline int UNITS_IsDead(Unit* pUnit)
{
    if (pUnit->flags & 0x10000)
        return 1;
    switch (pUnit->type)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0x0C;
    default:
        return (pUnit->flagsEx & 0x4000000) != 0;
    }
}
inline void* MonsterOwner_1403BD1C0(Unit* pUnit)
{
    if (pUnit->type == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pOwnerData;
    return nullptr;
}
struct DeathEvent_1403BD1C0
{
    Unit* pAttacker;                        // 0x00
    Unit* pUnit;                            // 0x08
    int nKind;                              // 0x10
    int nCount;                             // 0x14
    int nParam;                             // 0x18
    int nIndex;                             // 0x1C
    int n20;                                // 0x20
    int nSize;                              // 0x24
    void* p28;                              // 0x28
};

bool sub_000000014023D130(Unit* pUnit, bool p1, bool p2, bool p3, bool p4);   // 0x000000014023D130
void sub_0000000140363230(DeathEvent_1403BD1C0* pEvent);   // 0x0000000140363230
void sub_0000000140237D10(Unit* pUnit, Unit* pTarget);   // 0x0000000140237D10
void sub_00000001403F5EB0(Game* pGame, Unit* pUnit, void* pParams, int nParam);   // 0x00000001403F5EB0
void sub_00000001402EB5B0(Game* pGame, EventNode_1403BD1C0* pNode);   // 0x00000001402EB5B0
void sub_00000001402EC000(Game* pGame, Unit* pUnit, int nMode, unsigned nFrame, void* pArg, int n5, int n6, int n7);   // 0x00000001402EC000

// 0x00000001403BD1C0
void sub_00000001403BD1C0(Game* pGame, Unit* pAttacker, Unit* pUnit, int nUnused, int nUnused2, int nParam)
{
    if (!pUnit)
        return;
    if (UNITS_IsDead(pUnit))
        return;
    if (!sub_000000014023D130(pUnit, false, true, true, true))
        return;
    DeathEvent_1403BD1C0 tEvent;
    tEvent.n20 = 0;
    tEvent.p28 = nullptr;
    tEvent.pAttacker = pAttacker;
    tEvent.pUnit = pUnit;
    tEvent.nCount = 1;
    tEvent.nParam = nParam;
    tEvent.nIndex = -1;
    tEvent.nKind = 0x4D;
    tEvent.nSize = 0x38;
    sub_0000000140363230(&tEvent);
    sub_0000000140237D10(pUnit, pAttacker);
    sub_00000001403F5EB0(pGame, pUnit, MonsterOwner_1403BD1C0(pUnit), 0xB);
    for (EventNode_1403BD1C0* pNode = pUnit->pEvents; pNode; )
    {
        EventNode_1403BD1C0* pNext = pNode->pNext;
        if (pNode->nType == 2)
            sub_00000001402EB5B0(pGame, pNode);
        pNode = pNext;
    }
    sub_00000001402EC000(pGame, pUnit, 2, pGame->nFrame + 1, nullptr, 0, 0, 0);
}
