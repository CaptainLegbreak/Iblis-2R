# ai.py: writes monster AI functions from a shared set of verified declarations. AI(va, comment, params, body, needs)
import re
P={}
P['assert']='#include "D2Assert.h"\n'
P['game']='''struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nVersion;                 // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                              // 0x170
};
'''
P['gamef']='struct D2GameStrc;\n'
P['seed']='''struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);
    pSeed->nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}
'''
P['unit']='''struct D2MonStatsTxt;
struct D2AiControlStrc;
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
    struct D2SkillListStrc* pSkills;        // 0x40
    char unk0x48[0x70 - 0x48];
    int nAiState;                           // 0x70
};
struct D2PathStrc
{
    char unk0x00[0x70];
    struct D2UnitStrc* pTargetUnit;         // 0x70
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
    char unk0x40[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
    char unk0x128[0x1BD - 0x128];
    unsigned char nVersion;                 // 0x1BD
};
'''
P['roll']='''inline unsigned int ITEMS_RollRandomNumber(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SEED_RollRandomNumber(&pUnit->pSeed);
}
inline int RollPercent(D2UnitStrc* pUnit)
{
    return ITEMS_RollRandomNumber(pUnit) % 100;
}
'''
P['tick']='''struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
struct D2MonStatsTxt
{
    char unk0x00[0x90];
    short wAiParam[8][3];                   // 0x90
    char unk0xC0[0x1C4 - 0xC0];
    short nSkill1;                          // 0x1C4
    char unk0x1C6[0x1D4 - 0x1C6];
    unsigned char nSkill1Mode;              // 0x1D4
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
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};
'''
P['mode']='''struct ModeChange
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
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
// The monster attacks a target in the given mode.
inline void Attack(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTarget)
{
    ModeChange tModeChange;
    sub_00000001403E5120(pUnit, nMode, (SlotState_1403E5120*)&tModeChange);
    tModeChange.target = pTarget;
    sub_00000001403E4A40(pGame, &tModeChange, 1);
}
'''
P['idle']='void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0\n'
P['walk']='int sub_000000014042C800(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x000000014042C800\n// iblis: differs the third argument is the unit to walk to, passed whole in r8\n'
P['skill']='struct Game;\nstruct Unit;\nint UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430\n'
P['refresh']='void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760\n'
P['wait']='struct Game;\nstruct Unit;\nvoid sub_000000014042C720(Game* game, Unit* unit, int delay);   // 0x000000014042C720\n'
P['wait2']='struct Game;\nstruct Unit;\nvoid sub_000000014042C680(Game* game, Unit* unit, int delay);   // 0x000000014042C680\n'
P['aistate']='struct Game_14049DED0;\nstruct Unit_14049DED0;\nstruct AiData_14049DED0;\nvoid sub_0000000140441530(Game_14049DED0* pGame, Unit_14049DED0* pUnit, AiData_14049DED0* pAiControl, int nAiState);   // 0x0000000140441530\n'
P['kill']='void SUNITDMG_KillMonster(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x0000000140399A60\n'
P['target']='''inline D2UnitStrc* GetTargetUnit(D2PathStrc* pPath)
{
    if (!pPath)
        return nullptr;
    return pPath->pTargetUnit;
}
// The unit the monster's path leads to, unless that is the monster itself.
inline D2UnitStrc* GetPathTarget(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2UnitStrc* pTarget = GetTargetUnit(pUnit->pPath);
    return pTarget != pUnit ? pTarget : nullptr;
}
'''
P['command']='''struct AiCommand
{
    void* unk0x00;                          // 0x00
    void* unk0x08;                          // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int nTargetId;                          // 0x18
    unsigned char bDone;                    // 0x1C
    AiCommand* pNext;                       // 0x20
    void* unk0x28;                          // 0x28
};
'''
P['cmdget']='AiCommand* sub_0000000140339B40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nCommand);   // 0x0000000140339B40\n'
P['cmdset']='void sub_00000001403399D0(D2GameStrc* pGame, D2UnitStrc* pUnit, AiCommand* pCommand);   // 0x00000001403399D0\n'
O=['assert','game','gamef','seed','unit','roll','tick','mode','idle','walk','skill','refresh','wait','wait2','aistate','kill','target','command','cmdget','cmdset']
def AI(va,comment,body,needs,extra='',sig='void sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)',out='/home/claude/new/'):
    n=needs.split()
    s=''
    fwd=set()
    for k in O:
        if k in n:
            t=P[k]
            for f in('struct Game;\n','struct Unit;\n'):
                if f in t:
                    if f in fwd: t=t.replace(f,'')
                    fwd.add(f)
            s+=t
    # keep only the seed when used
    s+=extra
    s+='\n// '+comment.strip().replace('\n','\n// ')+'\n// 0x%016X\n'%int(va,16)+(sig%int(va,16) if '%' in sig else sig)+'\n{\n'+body.strip('\n')+'\n}\n'
    open(out+va+'.cpp','w').write(s)
