// Source/D2Game/src/Monster/MonsterUnique.cpp
struct Game;
struct Unit;

struct AiControl
{
    char p00[0x38];
    unsigned short nAiFlags;                // 0x38
    char p3A[0x26];
    Game* pbFound;                            // 0x60
    int dwOwnerGUIDEx;                      // 0x68
    int dwOwnerTypeEx;                      // 0x6C
};

struct MonsterData
{
    char p00[0x30];
    AiControl* ai;                  // 0x30
};

struct Unit
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int mode;                         // 0x0C
    MonsterData* pMonsterData;              // 0x10
};

struct ModeChange
{
    int nMode;                              // 0x00
    Unit* pUnit;                            // 0x08
    Unit* pTargetUnit;                      // 0x10
    int nX;                                 // 0x18
    int nY;                                 // 0x1C
    unsigned char nDirection;               // 0x20
    unsigned char nEvent;                   // 0x21
    unsigned short nUnk0x22;                // 0x22
    int nVelocity;                          // 0x24
    unsigned char nDistance;                // 0x28
    unsigned char bDone;                    // 0x29
    unsigned short nUnk0x2A;                // 0x2A
};

// std::bind(MinionCallback_KillMinion, std::placeholders::_1, pbFound) held in a function object
struct Placeholder
{
};
struct BoundArgs
{
    Game* pbFound;                            // 0x00
    Placeholder tUnit;                      // 0x08
};
struct MinionBind
{
    void (*pfFunction)(Unit*, Game*);       // 0x00
    BoundArgs tArgs;                        // 0x08
};
struct MinionFunction
{
    void* const* pVTable;                   // 0x00
    MinionBind tBind;                       // 0x08
    void* pUnused;                          // 0x20
};

extern void* const g_0000000141646970[];    // 0x0000000141646970
Unit* sub_000000014032BC80(Game* pbFound, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_000000014038CB80(Unit* pUnit, int nMode, ModeChange* pModeChange);   // 0x000000014038CB80
void D2GAME_ModeChange(Game* pbFound, ModeChange* pModeChange, int bForce);   // 0x000000014038C4A0
void sub_00000001403DC8E0(Unit* pUnit, Game* pbFound);   // 0x00000001403DC8E0
void sub_00000001402EF4D0(Unit* pUnit, MinionFunction* pFunction);   // 0x00000001402EF4D0

// When a leader dies: kills its minions, takes the leader off its own owner's control and puts that owner in mode 0.
// 0x00000001403DC960
void sub_00000001403DC960(Game* pbFound, Unit* pUnit, int nUMod, int bUnique)
{
    if (!pUnit || pUnit->mode != 0)
        return;
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return;
    AiControl* ai = pUnit->pMonsterData->ai;
    if (!ai || !ai->pbFound)
        return;
    Unit* pOwner = sub_000000014032BC80(ai->pbFound, ai->dwOwnerTypeEx, ai->dwOwnerGUIDEx);
    if (!pOwner)
        return;

    MinionBind tBind;
    tBind.pfFunction = sub_00000001403DC8E0;
    tBind.tArgs.pbFound = pbFound;
    MinionFunction tFunction;
    tFunction.tBind.pfFunction = tBind.pfFunction;
    tFunction.tBind.tArgs = tBind.tArgs;
    tFunction.pVTable = g_0000000141646970;
    sub_00000001402EF4D0(pUnit, &tFunction);

    if (pOwner->dwUnitType == 1)
    {
        AiControl* pOwnerControl = pOwner->pMonsterData ? pOwner->pMonsterData->ai : nullptr;
        pOwnerControl->dwOwnerGUIDEx = -1;
        pOwnerControl->nAiFlags &= 0xFFFC;
        pOwnerControl->dwOwnerTypeEx = 1;
        pOwnerControl->pbFound = pbFound;
    }
    if (pOwner == pUnit || pOwner->dwUnitType != 1)
        return;

    ModeChange tModeChange;
    sub_000000014038CB80(pOwner, 0, &tModeChange);
    D2GAME_ModeChange(pbFound, &tModeChange, 1);
}
