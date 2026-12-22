// Kills a unit for an attacker: nothing for a dead unit or one that may not die now (0x140284120); otherwise posts
// the death event (kind 0x4D), records the killer, lets the AI react (0x140441530 with the monster's owner data),
// runs the unit's type-2 event nodes and starts the death animation event one frame on.
struct Game
{
    char a000[0x170];
    int nFrame;                             // 0x170
};
struct MonsterData_1404156A0
{
    char a00[0x38];
    void* pOwnerData;                       // 0x38
};
struct EventNode_1404156A0
{
    unsigned char nType;                    // 0x00
    char a01[0x37];
    EventNode_1404156A0* pNext;             // 0x38
};
struct Unit
{
    int type, cls, id, mode;
    MonsterData_1404156A0* pMonsterData;    // 0x10
    char a18[0x10C];
    unsigned flags, flagsEx;                // 0x124, 0x128
    char a12C[0x1C];
    EventNode_1404156A0* pEvents;           // 0x148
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
inline void* MonsterOwner_1404156A0(Unit* pUnit)
{
    if (pUnit->type == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pOwnerData;
    return nullptr;
}
struct DeathEvent_1404156A0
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

bool sub_0000000140284120(Unit* pUnit, bool p1, bool p2, bool p3, bool p4);   // 0x0000000140284120
void sub_00000001403AEF40(DeathEvent_1404156A0* pEvent);   // 0x00000001403AEF40
void sub_000000014027EC60(Unit* pUnit, Unit* pTarget);   // 0x000000014027EC60
void sub_0000000140441530(Game* pGame, Unit* pUnit, void* pParams, int nParam);   // 0x0000000140441530
void sub_0000000140335020(Game* pGame, EventNode_1404156A0* pNode);   // 0x0000000140335020
void sub_0000000140336310(Game* pGame, Unit* pUnit, int nMode, unsigned nFrame, void* pArg, int n5, int n6, int n7);   // 0x0000000140336310

// 0x00000001404156A0
void sub_00000001404156A0(Game* pGame, Unit* pAttacker, Unit* pUnit, int nUnused, int nUnused2, int nParam)
{
    if (!pUnit)
        return;
    if (UNITS_IsDead(pUnit))
        return;
    if (!sub_0000000140284120(pUnit, false, true, true, true))
        return;
    DeathEvent_1404156A0 tEvent;
    tEvent.n20 = 0;
    tEvent.p28 = nullptr;
    tEvent.pAttacker = pAttacker;
    tEvent.pUnit = pUnit;
    tEvent.nCount = 1;
    tEvent.nParam = nParam;
    tEvent.nIndex = -1;
    tEvent.nKind = 0x4D;
    tEvent.nSize = 0x38;
    sub_00000001403AEF40(&tEvent);
    sub_000000014027EC60(pUnit, pAttacker);
    sub_0000000140441530(pGame, pUnit, MonsterOwner_1404156A0(pUnit), 0xB);
    for (EventNode_1404156A0* pNode = pUnit->pEvents; pNode; )
    {
        EventNode_1404156A0* pNext = pNode->pNext;
        if (pNode->nType == 2)
            sub_0000000140335020(pGame, pNode);
        pNode = pNext;
    }
    sub_0000000140336310(pGame, pUnit, 2, pGame->nFrame + 1, nullptr, 0, 0, 0);
}
