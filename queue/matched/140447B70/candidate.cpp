struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2PathInfoStrc* pPathInfo;         // 0x40
    char unk0x48[0x70 - 0x48];
    int nState;                             // 0x70
};
struct D2PathStrc
{
    unsigned short nXOffset;                // 0x00
    unsigned short nXPos;                   // 0x02
    unsigned short nYOffset;                // 0x04
    unsigned short nYPos;                   // 0x06
    char unk0x08[0x70 - 0x08];
    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwMode;                             // 0x0C
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[0x38 - 0x30];
    D2PathStrc* pPath;                      // 0x38
    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x148 - 0x12C];
    struct UnitEvent* pLinkedUnits;         // 0x148
    char unk0x150[0x1BD - 0x150];
    unsigned char nVersion;                 // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill[8];                        // 0x1C4
    unsigned char nSkillMode[8];            // 0x1D4
};
struct D2AiControlStrc
{
    int nState;                             // 0x00
    char unk0x04[0x44 - 0x04];
    int dwAiParam[3];                       // 0x44
    struct AiCommand* pCommands;            // 0x50
};
struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;            // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x20 - 0x18];
    int nTargetDistance;                    // 0x20
    int bCombat;                            // 0x24
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
    char unk0x30[0x38 - 0x30];
    unsigned char nDifficulty;              // 0x3C
};
struct ModeChange
{
    int mode;                               // 0x00
    D2UnitStrc* unit;                       // 0x08
    D2UnitStrc* target;                     // 0x10
    int x, y;                               // 0x18
    unsigned char direction, event;         // 0x20
    unsigned short pad22;
    int velocity;                           // 0x24
    unsigned char distance, pad29;          // 0x28
    unsigned short pad2A;
};
struct SlotState_14038CB80;
void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, SlotState_14038CB80* pState);   // 0x000000014038CB80
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    sub_000000014038C4A0(pGame, &tModeChange, 1);
}
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
int sub_00000001403D4A30(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the third argument is the unit to walk to, passed whole in r8
inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}

struct FindContext_140447B70
{
    char unk0x00[0x18];
    int nRange;                             // 0x18
    char unk0x1C[0x68 - 0x1C];
};
D2UnitStrc* sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0
// iblis: differs this caller uses the unit it returns in rax
bool sub_0000000140239DF0(D2UnitStrc* pUnit);   // 0x0000000140239DF0
int sub_000000014023C6E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x000000014023C6E0
D2UnitStrc* sub_0000000140447B20(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x0000000140447B20
int sub_00000001403D4F30(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x00000001403D4F30

// Follower: attacks beside its target, uses skill 300 on or walks to a unit it finds in reach, otherwise keeps near its target or stalls.
// 0x0000000140447B70
void sub_0000000140447B70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const int nDistance = pAiTickParam->nTargetDistance;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    if (pTarget && pAiTickParam->bCombat)
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    if (!sub_0000000140239DF0(pUnit))
    {
        FindContext_140447B70 tContext;
        tContext.nRange = 25;
        D2UnitStrc* pFound = sub_00000001403BC5D0(pGame, pUnit, &tContext, (void*)sub_0000000140447B20, 1);
        if (pFound)
        {
            if (sub_000000014023C6E0(pUnit, pFound, 0, nullptr))
                AITACTICS_UseSkill(pGame, pUnit, 8, 300, pFound, 0, 0);
            else
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pFound, 0);
            return;
        }
    }
    if (nDistance < pMonStatsTxt->wAiParam[0][nDifficulty])
        sub_00000001403D4F30(pGame, pUnit, pTarget, (unsigned char)pMonStatsTxt->wAiParam[1][nDifficulty], 0);
    else
        sub_00000001403D47E0(pGame, pUnit, 25);
}
