# aip.py: monster AI functions from D2 1.14d's own source (Iblis-Codex) with this build's inlining. FN(...) describes one; the grid tries the
# small source choices (seed roll, difficulty type, order of the locals) in one unit per core and match.py judges the best.
import sys,itertools,random,subprocess,os,re,json
sys.path.insert(0,'/home/claude/s')
from ai import P
Q=dict(P)
Q['game']=P['game']; 
Q['mon']='''struct D2MonStatsTxt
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
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};
'''
Q['unit']=P['unit'].replace('int nAiState;                           // 0x70','int nState;                             // 0x70').replace('''    struct D2UnitStrc* pTargetUnit;         // 0x70
};''','''    struct D2UnitStrc* pTargetUnit;         // 0x70
};
struct D2SkillListStrc
{
    struct D2SkillStrc* pFirstSkill;                      // 0x00
    void* pLeftSkill;                       // 0x08
    void* pRightSkill;                      // 0x10
};''').replace('struct D2SkillListStrc* pSkills;        // 0x40','struct D2PathInfoStrc* pPathInfo;         // 0x40').replace('''    char unk0x40[0x124 - 0x40];''','''    char unk0x40[0x88 - 0x40];
    struct D2StatListStrc* stats;           // 0x88
    char unk0x90[0x100 - 0x90];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x124 - 0x108];''')
assert '    char unk0x128[0x1BD - 0x128];' in Q['unit']
Q['unit']=Q['unit'].replace('    char unk0x128[0x1BD - 0x128];','    unsigned int secondaryFlags;            // 0x128\n    char unk0x12C[0x148 - 0x12C];\n    struct UnitEvent* pLinkedUnits;         // 0x148\n    char unk0x150[0x1BD - 0x150];')
Q['mode']=P['mode'][:P['mode'].index('// The monster attacks')]
Q['attack']='''__forceinline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    sub_000000014038C4A0(pGame, &tModeChange, 1);
}
'''
Q['attackxy']='''__forceinline void AITACTICS_ChangeModeAndTargetCoordinates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.x = nX;
    tModeChange.y = nY;
    sub_000000014038C4A0(pGame, &tModeChange, 1);
}
'''
Q['walkf']='''inline void AITACTICS_WalkToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, nFlags);
}
'''
Q['aipstruct']='''struct D2PathInfoStrc
{
    char unk0x00[0x20];
    int nField20;                           // 0x20
    int nVelocity;                          // 0x24
    unsigned char nMaxDistance;             // 0x28
};
'''
Q['aiparam']='''inline D2PathInfoStrc* MONSTERS_GetPathInfo(D2UnitStrc* pUnit)
{
@GP@}
// How the monster moves next: its path type, speed and distance; 0 leaves one as it is.
inline void MONSTERMODE_SetVelocityParams(D2PathInfoStrc* pPathInfo, int nPathType, int nVelocity, unsigned char nMaxDistance)
{
    if (nPathType)
        pPathInfo->nField20 = nPathType;
    if (nVelocity)
        pPathInfo->nVelocity = nVelocity;
    if (nMaxDistance)
    {
        if (nMaxDistance >= 78)
            nMaxDistance = 77;
        pPathInfo->nMaxDistance = nMaxDistance;
    }
}
inline void AITACTICS_SetAiParam(D2UnitStrc* pUnit, int nParam, int nValue, unsigned char nArg)
{
    MONSTERMODE_SetVelocityParams(MONSTERS_GetPathInfo(pUnit), nParam, nValue, nArg);
}
'''
GP=['    if (!pUnit || pUnit->dwUnitType != 1)\n        return nullptr;\n    if (pUnit->pMonsterData)\n        return pUnit->pMonsterData->pPathInfo;\n    return nullptr;\n',
'    return pUnit && pUnit->dwUnitType == 1 && pUnit->pMonsterData ? pUnit->pMonsterData->pPathInfo : nullptr;\n',
'    if (!pUnit || pUnit->dwUnitType != 1)\n        return nullptr;\n    D2MonsterDataStrc* const& pMonsterData = pUnit->pMonsterData;\n    if (pMonsterData)\n        return pMonsterData->pPathInfo;\n    return nullptr;\n']
Q['useskill']='''inline void AITACTICS_UseSkill(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMode, int nSkillId, D2UnitStrc* pTarget, int nX, int nY)
{
    UseSkill((Game*)pGame, (Unit*)pUnit, nMode, nSkillId, (Unit*)pTarget, nX, nY, 0);
}
'''
O=['assert','game','gamef','seed0','unit','mon','mode','attack','attackxy','idle','walk','walkf','skill','useskill','refresh','aipstruct','wait','wait2','aistate','kill','target','unitxy','walkaway0','walkclose','life','selcol','findcb','room','states','tables','skillrec','canspawn','event','hit','walkfn','escape','place','server','freecmd','command','cmdget','cmdset']
Q['seed0']='''struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
'''
Q['unitxy']='''struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[0x10 - 0x08];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};
inline int PATH_GetXPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nXPos;
}
inline int PATH_GetYPosition(D2PathStrc* pPath)
{
    D2_ASSERT(pPath);
    return pPath->nYPos;
}
inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nXPos;
    default:
        if (pUnit->pPath)
            return PATH_GetXPosition(pUnit->pPath);
        return 0;
    }
}
inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return ((D2StaticPathStrc*)pUnit->pPath)->nYPos;
    default:
        if (pUnit->pPath)
            return PATH_GetYPosition(pUnit->pPath);
        return 0;
    }
}
'''
Q['walkaway0']='int sub_00000001403D4E40(void* pGame, void* pUnit, int nX, int nY, unsigned char nDistance, int nZero, short nFlags);   // 0x00000001403D4E40\n'
Q['walkaway']='''// Walks away from the target, at most so many steps.
__forceinline int AITACTICS_WalkAwayFromTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nMaxDistance, int bDeleteEvent)
{
    if (!pUnit || !pTarget)
        return 0;
    if (nMaxDistance > 5)
        AITACTICS_SetAiParam(pUnit, 0, 0, nMaxDistance);
    const short nFlags = bDeleteEvent ? 4 : 0;
    const int nY = CLIENTS_GetUnitY(pTarget);
    const int nX = CLIENTS_GetUnitX(pTarget);
    return sub_00000001403D4E40(pGame, pUnit, nX, nY, nMaxDistance, 0, nFlags);
}
'''
Q['randpath']='''// Walks to the target along one of two kinds of path.
@FI@ int AITACTICS_WalkToTargetWithRandomPathType(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nNewDistance, int bDeleteEvent)
{
    int nPathType = 6;
    if ((AI_RollUnitSeed(pUnit) & 0xFF) < 128)
        nPathType = 5;
    AITACTICS_SetAiParam(pUnit, nPathType, 0, nNewDistance);
    return sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, 1, bDeleteEvent ? 4 : 0);
}
'''
Q['walkclose']='int AITACTICS_WalkCloseToUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nMaxDistance);   // 0x00000001403D5110\n'
Q['life']='int sub_000000014023A4B0(D2UnitStrc* pUnit);   // 0x000000014023A4B0\n'
Q['selcol']='D2UnitStrc* sub_00000001403BCF90(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pDistance, int* pCombat);   // 0x00000001403BCF90\n'
Q['findcb']='void sub_00000001403BC5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x00000001403BC5D0\n'
Q['room']='struct D2ActiveRoomStrc;\nD2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0\n'
Q['hit']='''inline int AIUTIL_IsGettingHit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType != 1 || !pUnit->pMonsterData)
        return 0;
    const int nAiState = pUnit->pMonsterData->nState;
    return nAiState == 3 || nAiState == 19;
}
'''
Q['walkfn']='''inline void AITACTICS_WalkToTargetUnitWithSteps(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps)
{
    sub_00000001403D4A30(pGame, pUnit, pTarget, 2, 0, 0, nSteps, 0);
}
inline void AITACTICS_RunToTargetUnitWithFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned short nFlags)
{
    sub_00000001403D4A30(pGame, pUnit, pTarget, 15, 0, 0, 1, nFlags);
}
inline void AITACTICS_RunToTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    sub_00000001403D4A30(pGame, pUnit, pTarget, 15, 0, 0, 1, 0);
}
'''
Q['command']='''struct AiCommand
{
    AiCommand* pNext;                       // 0x00
    AiCommand* pPrev;                       // 0x08
    int nCommand;                           // 0x10
    int nTargetType;                        // 0x14
    int y;                                  // 0x18
    int nKind;                              // 0x1C
    int nNext;                              // 0x20
    int n24;                                // 0x24
    void* p28;                              // 0x28
};
'''
Q['escape']='int sub_00000001403D5850(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nPathType, int nMove, int nDirection);   // 0x00000001403D5850\n'
Q['place']='int sub_0000000140447EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2UnitStrc* pTarget, int nX, int nY);   // 0x0000000140447EB0\n'
Q['server']='D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80\n'
Q['freecmd']='void sub_00000001402EEED0(void* pGame, D2UnitStrc* pUnit);   // 0x00000001402EEED0\n'
Q['tables']='''struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
    char unk0x2D4[0xF98 - 0x2D4];
    int nMonStatsTxtRecordCount;            // 0xF98
    char unk0xF9C[0x1500 - 0xF9C];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int MONSTERS_ValidateMonsterId(unsigned char nVersion, @VS@)
{
@VM@}
'''
Q['canspawn']='''int sub_0000000140447D00(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6);   // 0x0000000140447D00
inline int MONSTERSPAWN_CanSpawnMonster(unsigned char nVersion, int nMonsterId, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
@MW@}
'''
Q['event']='struct Game;\nstruct Unit;\nvoid EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x00000001402EC310\n'
PFH='inline @PRT@ AI_GetParam(D2MonStatsTxt* pMonStatsTxt, int nParam, @PF@ nDifficulty)\n{\n    return pMonStatsTxt->wAiParam[nParam][nDifficulty];\n}\n'
PF=['unsigned char','int','unsigned long long','const unsigned char','unsigned int','const unsigned int&','const unsigned long long&','unsigned short','unsigned long long const','const unsigned char&']
VM=['    const int nRecords = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;\n    return nMonsterId >= nRecords ? -1 : nMonsterId;\n']
VS=['int nMonsterId']
MW=['    return sub_0000000140447D00(nVersion, MONSTERS_ValidateMonsterId(nVersion, nMonsterId), pRoom, nX, nY, 0);\n','    nMonsterId = MONSTERS_ValidateMonsterId(nVersion, nMonsterId);\n    return sub_0000000140447D00(nVersion, nMonsterId, pRoom, nX, nY, 0);\n','    const int nValidId = MONSTERS_ValidateMonsterId(nVersion, nMonsterId);\n    return sub_0000000140447D00(nVersion, nValidId, pRoom, nX, nY, 0);\n']
Q['states']='''struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x1C
};
'''
H_STATE='''__forceinline unsigned int* StateBits(D2StatListStrc* pStats)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStats) + 0xB30);
}
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->dwUnitType)
    {
    default:
        return 0;
    case 0:
    case 1:
    case 3:
        if (nState < DATATBLS_GetDataTables(pUnit->nVersion)->nStates)
        {
            D2StatListStrc* pStats = pUnit->stats;
            if (!pStats)
                return 0;
            if (pStats->nFlags >= 0)
                return 0;
            return (StateBits(pStats)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
        return 0;
    }
}
'''
H_ENABLE='''inline unsigned char GetVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
__forceinline void EnableState(D2UnitStrc* pUnit, int nState)
{
    if (nState < 0)
        return;
    D2_ASSERT(pUnit);
    if (nState < DATATBLS_GetDataTables(GetVersion(pUnit))->nStates)
    {
        D2StatListStrc* pStats = pUnit->stats;
        if (pStats && pStats->nFlags < 0 && nState < 511)
        {
            const unsigned long long nIndex = static_cast<unsigned long long>(nState) >> 5;
            const unsigned int nMask = 1u << (unsigned(nState) & 31);
            const unsigned int nOld = StateBits(pStats)[nIndex];
            StateBits(pStats)[nIndex] = nOld | nMask;
            if (!(nOld & nMask))
            {
                const unsigned char nVersion = pUnit->nVersion;
                const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStates + 31) / 32;
                StateBits(pStats)[nIndex + nOffset] |= nMask;
                Record_140180910* pRecord = sub_0000000140180910(nVersion, nState);
                if (pRecord && (pRecord->nStateFlags & 2))
                    pUnit->secondaryFlags |= 8;
            }
        }
        sub_0000000140262540(pUnit);
    }
}
'''
H_ENABLE0='''struct Record_140180910
{
    char p00[0x12];
    unsigned char nStateFlags;              // 0x12
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
'''
H_SKILL='''int sub_000000014024B130(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
// iblis: differs the unit and its skill record under the type names this unit uses
inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, short nSkillId)
{
    if (!pUnit->pSkills)
        return nullptr;
    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
        return nullptr;
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
                pHighestLevelSkill = pSkill;
            else if (pSkill->nOwnerGUID == -1)
                pHighestLevelSkill = pSkill;
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
                pHighestLevelSkill = pSkill;
        }
    }
    return pHighestLevelSkill;
}
inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += sub_000000014024B130(pUnit, pSkill, 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nVersion));
}
'''
Q['skillrec']='''struct D2SkillsTxtRecord
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxtRecord* pSkillsTxt;          // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};
'''
DEP={'states':['unit'],'skillrec':['unit','tables'],'tables':['assert','game'],'canspawn':['room','tables'],'walkfn':['walk'],'randpath':['aiparam','walk'],'walkaway':['unitxy','aiparam','walkaway0'],'unitxy':['unit','assert'],'attack':['mode'],'attackxy':['mode'],'walkf':['walk'],'useskill':['skill'],'mode':['unit'],'unit':['seed0'],'mon':['unit']}
AUTO=[('STATES_CheckState','states'),('EnableState','states'),('SKILLS_GetSkillLevel','skillrec'),('MONSTERS_ValidateMonsterId','tables'),('DATATBLS_GetDataTables','tables'),('sub_0000000140447D00','canspawn'),('MONSTERSPAWN_CanSpawnMonster','canspawn'),('EVENT_SetEvent','event'),('sub_00000001403D5850','escape'),('sub_0000000140447EB0','place'),('sub_000000014032BC80','server'),('sub_00000001402EEED0','freecmd'),('AITACTICS_WalkToTargetUnitWithSteps','walkfn'),('AITACTICS_RunToTargetUnit','walkfn'),('AITACTICS_WalkToTargetWithRandomPathType','randpath'),('AITACTICS_WalkAwayFromTarget','walkaway'),('AITACTICS_WalkCloseToUnit','walkclose'),('CLIENTS_GetUnitX','unitxy'),('CLIENTS_GetUnitY','unitxy'),('sub_000000014023A4B0','life'),('sub_00000001403BCF90','selcol'),('sub_00000001403BC5D0','findcb'),('UNITS_GetRoom','room'),('AIUTIL_IsGettingHit','hit'),('AITACTICS_ChangeModeAndTargetUnit','attack'),('AITACTICS_ChangeModeAndTargetCoordinates','attackxy'),('sub_00000001403D47E0','idle'),('AITACTICS_WalkToTargetUnitWithFlags','walkf'),('sub_00000001403D4A30','walk'),('AITACTICS_UseSkill(','useskill'),('AITACTICS_SetAiParam','aiparam'),
 ('sub_00000001403D4950','wait'),('sub_00000001403D48B0','wait2'),('sub_00000001403F5EB0','aistate'),('sub_000000014032D070','refresh'),('SUNITDMG_KillMonster','kill'),('GetPathTarget','target'),('AiCommand* ','command'),('AiCommand t','command'),('sub_00000001402EF0E0','cmdget'),('sub_00000001402EEF70','cmdset'),('D2_ASSERT','assert'),('ModeChange ','mode')]
ROLL='''inline unsigned int AI_RollSeed(D2SeedStrc* pSeed)
{
@R@@ST@    return (unsigned int)nSeed;
}
@RP@'''
R=['    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;\n','    unsigned long long nSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;\n',
'    unsigned long long nSeed = pSeed->nHighSeed;\n    nSeed += 0x6AC690C5ull * pSeed->nLowSeed;\n',
'    unsigned long long nSeed = pSeed->nLowSeed;\n    nSeed = nSeed * 0x6AC690C5ull + pSeed->nHighSeed;\n',
'    const D2SeedStrc tSeed = *pSeed;\n    unsigned long long nSeed = 0x6AC690C5ull * tSeed.nLowSeed + tSeed.nHighSeed;\n']
if os.environ.get('SEEDLOC'):
    R=[R[0],R[1],
'    const unsigned int nLow = pSeed->nLowSeed;\n    const unsigned int nHigh = pSeed->nHighSeed;\n    const unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;\n',
'    const unsigned int nHigh = pSeed->nHighSeed;\n    const unsigned int nLow = pSeed->nLowSeed;\n    const unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;\n',
'    const unsigned long long nProduct = 0x6AC690C5ull * pSeed->nLowSeed;\n    const unsigned long long nSeed = nProduct + pSeed->nHighSeed;\n',
'    const unsigned int nHigh = pSeed->nHighSeed;\n    const unsigned long long nProduct = 0x6AC690C5ull * pSeed->nLowSeed;\n    const unsigned long long nSeed = nHigh + nProduct;\n',
'    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed;\n    nSeed += pSeed->nHighSeed;\n']
ST=['    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n    pSeed->nLowSeed = (unsigned int)nSeed;\n','    pSeed->nLowSeed = (unsigned int)nSeed;\n    pSeed->nHighSeed = (unsigned int)(nSeed >> 32);\n']
RP=['inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    return AI_RollSeed(&pUnit->pSeed);\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollSeed(&pUnit->pSeed) % 100;\n}\n',
 'inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return AI_RollSeed(&pUnit->pSeed);\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) % 100;\n}\n']
for _a in ('    D2_ASSERT(pUnit);\n',''):
    for _r in (R[0],R[1],R[3]):
        for _s in ST:
            RP.append('inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+_a+(_r+_s).replace('pSeed->','pUnit->pSeed.')+'    return (unsigned int)nSeed;\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) % 100;\n}\n')
for _a,_b in (('    D2_ASSERT(pUnit);\n',''),('',''),('','    D2_ASSERT(pUnit);\n')):
    for _s in ST:
        RP.append('inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+_a+(R[0]+_s).replace('pSeed->','pUnit->pSeed.')+'    return (unsigned int)nSeed;\n}\ninline unsigned int AI_RollLimited(D2UnitStrc* pUnit, int nMax)\n{\n'+_b+'    if (nMax <= 0)\n        return 0;\n    if ((nMax - 1) & nMax)\n        return AI_RollUnitSeed(pUnit) % (unsigned int)nMax;\n    return AI_RollUnitSeed(pUnit) & (nMax - 1);\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollLimited(pUnit, 100);\n}\n')
RPY=[]
_S1='inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)\n{\n    unsigned long long nSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;\n%s    return (unsigned int)nSeed;\n}\n'
_S2='inline unsigned int SEED_RollRandomNumber(D2UnitStrc* pUnit)\n{\n%s    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;\n%s    return (unsigned int)nSeed;\n}\n'
_L='inline %s SEED_RollLimitedRandomNumber(%s, int nMax)\n{\n%s    if (nMax <= 0)\n        return 0;\n    if (%s)\n        return SEED_RollRandomNumber(%s) %% %s;\n    return SEED_RollRandomNumber(%s) & (nMax - 1);\n}\n'
_P='inline %s AI_RollPercentage(D2UnitStrc* pUnit)\n{\n%s    return SEED_RollLimitedRandomNumber(%s, 100);\n}\ninline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    return SEED_RollRandomNumber(%s);\n}\n'
_P2='inline %s AI_RollPercentage(D2UnitStrc* pUnit)\n{\n%s    return SEED_RollRandomNumber(%s) %% 100;\n}\ninline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n    return SEED_RollRandomNumber(%s);\n}\n'
_AS='    D2_ASSERT(pUnit);\n'
for _st in ST:
    for _rt in ('unsigned int','int'):
        for _md in ('nMax','(unsigned int)nMax'):
            RPY.append(_S1%_st+_L%(_rt,'D2SeedStrc* pSeed','','(nMax - 1) & nMax','pSeed',_md,'pSeed')+_P%('int',_AS,'&pUnit->pSeed','&pUnit->pSeed'))
            for _k in range(3):
                _u=_st.replace('pSeed->','pUnit->pSeed.')
                RPY.append(_S2%(_AS if _k==0 else '',_u)+_L%(_rt,'D2UnitStrc* pUnit',_AS if _k==1 else '','(nMax - 1) & nMax','pUnit',_md,'pUnit')+_P%('int',_AS if _k==2 else '','pUnit','pUnit'))
    RPY.append(_S1%_st+_P2%('int',_AS,'&pUnit->pSeed','&pUnit->pSeed'))
TPS=[]
for _rt in ('int','short'):
    for _b in ('    return pAiTickParam->pMonstatsTxt->wAiParam[nParam][pAiTickParam->nDifficulty];\n','    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;\n    const int nDifficulty = pAiTickParam->nDifficulty;\n    return pMonStatsTxt->wAiParam[nParam][nDifficulty];\n','    const unsigned char nDifficulty = pAiTickParam->nDifficulty;\n    return pAiTickParam->pMonstatsTxt->wAiParam[nParam][nDifficulty];\n','    return AI_GetParamOf(pAiTickParam->pMonstatsTxt, nParam, pAiTickParam->nDifficulty);\n','    return pAiTickParam->pMonstatsTxt->wAiParam[nParam][(unsigned int)pAiTickParam->nDifficulty];\n'):
        TPS.append(('inline int AI_GetParamOf(D2MonStatsTxt* pMonStatsTxt, int nParam, int nDifficulty)\n{\n    return pMonStatsTxt->wAiParam[nParam][nDifficulty];\n}\n' if 'ParamOf' in _b else '')+'inline '+_rt+' AI_GetTickParam(D2AiTickParamStrc* pAiTickParam, int nParam)\n{\n'+_b+'}\n')
RQ=['(int)(AI_RollSeed(pSeed) % 100)','(int)SEED_RollLimitedRandomNumber(pSeed, 100)','(int)(AI_RollSeed(&pUnit->pSeed) % 100)','(int)SEED_RollLimitedRandomNumber(&pUnit->pSeed, 100)']
RLIM='inline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)\n{\n    if (nMax <= 0)\n        return 0;\n    if ((nMax - 1) & nMax)\n        return AI_RollSeed(pSeed) % (unsigned int)nMax;\n    return AI_RollSeed(pSeed) & (nMax - 1);\n}\n'
def RPUF():
    K='0x6AC690C5ull'; L='pUnit->pSeed.nLowSeed'; H='pUnit->pSeed.nHighSeed'
    N=['unsigned long long nSeed = %s;\n    nSeed += %s * %s;'%(H,K,L),
       'const unsigned long long nHigh = %s;\n    const unsigned long long nSeed = nHigh + %s * %s;'%(H,K,L),
       'const unsigned long long nProduct = %s * %s;\n    const unsigned long long nSeed = %s + nProduct;'%(K,L,H),
       'const unsigned long long nProduct = %s * %s;\n    const unsigned long long nSeed = nProduct + %s;'%(K,L,H),
       'unsigned long long nSeed = %s * %s;\n    nSeed += %s;'%(K,L,H),
       'unsigned long long nSeed = (unsigned long long)%s * 0x6AC690C5 + %s;'%(L,H),
       'const unsigned int nHigh = %s;\n    const unsigned int nLow = %s;\n    const unsigned long long nSeed = nHigh + %s * nLow;'%(H,L,K),
       'const unsigned int nLow = %s;\n    const unsigned int nHigh = %s;\n    const unsigned long long nSeed = nHigh + %s * nLow;'%(L,H,K),
       'const unsigned long long nOld = *(unsigned long long*)&pUnit->pSeed;\n    const unsigned long long nSeed = %s * (unsigned int)nOld + (nOld >> 32);'%K]
    hi='    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);\n'; lo='    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;\n'
    o=[]
    for n in N:
        for s in (hi+lo,lo+hi):
            for a in ('    D2_ASSERT(pUnit);\n',''):
                for m in ('unsigned int','int'):
                    o.append('inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n%s    %s\n%s    return (unsigned int)nSeed;\n}\ninline %s AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) %% 100;\n}\n'%(a,n,s,m))
    return o
LOC=dict(s='@PSL@',T='    D2UnitStrc* pTarget = pAiTickParam->pTarget;\n',C='    const int bCombat = pAiTickParam->bCombat;\n',M='    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;\n',A='    D2_ASSERT(pUnit);\n',
 K='    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;\n',D='    const int nDistance = pAiTickParam->nTargetDistance;\n',N='@ND@',V='    int nDistance = pAiTickParam->nTargetDistance;\n',d='    const int nTickDistance = pAiTickParam->nTargetDistance;\n    const int& nDistance = nTickDistance;\n',c='    const int bTickCombat = pAiTickParam->bCombat;\n    const int& bCombat = bTickCombat;\n',t='    D2UnitStrc* pTickTarget = pAiTickParam->pTarget;\n    D2UnitStrc*& pTarget = pTickTarget;\n',m='    D2MonStatsTxt* const pTickMonStatsTxt = pAiTickParam->pMonstatsTxt;\n    D2MonStatsTxt* const& pMonStatsTxt = pTickMonStatsTxt;\n',k='    D2AiControlStrc* const pTickAiControl = pAiTickParam->pAiControl;\n    D2AiControlStrc* const& pAiControl = pTickAiControl;\n')
NDS=['    const unsigned char nDifficulty = pAiTickParam->nDifficulty;\n','    const unsigned long long nDifficulty = pAiTickParam->nDifficulty;\n','    const unsigned char nTickDifficulty = pAiTickParam->nDifficulty;\n    const unsigned char& nDifficulty = nTickDifficulty;\n','    const int nDifficulty = pAiTickParam->nDifficulty;\n','    const unsigned long long nTickDifficulty = pAiTickParam->nDifficulty;\n    const unsigned long long& nDifficulty = nTickDifficulty;\n']
NDS+=['    const unsigned int nDifficulty = pAiTickParam->nDifficulty;\n','    const unsigned int nTickDifficulty = pAiTickParam->nDifficulty;\n    const unsigned int& nDifficulty = nTickDifficulty;\n','    const unsigned int nDifficulty = (unsigned int)(unsigned long long)pAiTickParam->nDifficulty;\n','    unsigned char nDifficulty = pAiTickParam->nDifficulty;\n','    unsigned long long nDifficulty = pAiTickParam->nDifficulty;\n']
SIG='void sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)'
RPX=[]
_A='D2_ASSERT(pUnit);'
_LD=['const unsigned int nLow = pUnit->pSeed.nLowSeed;','const unsigned int nHigh = pUnit->pSeed.nHighSeed;']
def _mk(lines):
    return 'inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)\n{\n'+''.join('    '+l+'\n' for l in lines if l)+'    return (unsigned int)nSeed;\n}\ninline int AI_RollPercentage(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) % 100;\n}\n'
_W=['pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);','pUnit->pSeed.nLowSeed = (unsigned int)nSeed;']
for a in range(16):
    A=[_A if a>>k&1 else '' for k in range(4)]
    for w in (_W,_W[::-1]):
        RPX.append(_mk([A[0],_LD[0],A[1],_LD[1],A[2],'const unsigned long long nSeed = 0x6AC690C5ull * nLow + nHigh;',A[3]]+w))
        RPX.append(_mk([A[0],_LD[0],A[1],'const unsigned long long nProduct = 0x6AC690C5ull * nLow;',A[2],'const unsigned long long nSeed = nProduct + pUnit->pSeed.nHighSeed;',A[3]]+w))
        RPX.append(_mk([A[0],_LD[0],_LD[1],A[1],'const unsigned long long nProduct = 0x6AC690C5ull * nLow;',A[2],'const unsigned long long nSeed = nProduct + nHigh;',A[3]]+w))
        RPX.append(_mk([A[0],_LD[1],A[1],'const unsigned long long nProduct = 0x6AC690C5ull * pUnit->pSeed.nLowSeed;',A[2],'const unsigned long long nSeed = nHigh + nProduct;',A[3]]+w))
if os.environ.get('FR'):   # FR=1: every roll helper is __forceinline
    ROLL=ROLL.replace('inline ','__forceinline '); RP[:]=[x_.replace('inline ','__forceinline ') for x_ in RP]; RPX[:]=[x_.replace('inline ','__forceinline ') for x_ in RPX]; RPY[:]=[x_.replace('inline ','__forceinline ') for x_ in RPY]; RLIM=RLIM.replace('inline ','__forceinline ')
def FN(va,comment,order,body,needs='',extra='',axes=None,n=3,limit=2400,sig=SIG,show=True,rp=None,seed=1,pf=False,PRE=(),okx=None):
    """order: list of strings over T C M A K D N (order of the locals); names starting lower-case are given in body."""
    order=order if isinstance(order,list) else [order]
    pfn=os.environ.get('PF') is not None or pf
    tpf=os.environ.get('TPF')
    if tpf:
        _r=lambda x: re.sub(r'\bPARAM\((\d)\)',r'AI_GetTickParam(pAiTickParam, \1)',x)
        body=_r(body); axes={k_:[_r(x_) for x_ in v_] for k_,v_ in (axes or {}).items()}
        order=[o_.replace('N','') for o_ in order]; order=list(dict.fromkeys(order+[o_.replace('M','') for o_ in order if 'pMonStatsTxt->' not in body+str(axes)]))
        extra='@TP@'+extra; axes['TP']=TPS
    body=re.sub(r'\bPARAM\((\d)\)',r'AI_GetParam(pMonStatsTxt, \1, nDifficulty)' if pfn else r'pMonStatsTxt->wAiParam[\1][nDifficulty]',body); body=re.sub(r'\bIDLE\(',r'sub_00000001403D47E0(pGame, pUnit, ',body)
    if axes: axes={k_:[re.sub(r'\bIDLE\(',r'sub_00000001403D47E0(pGame, pUnit, ',re.sub(r'\bPARAM\((\d)\)',(r'AI_GetParam(pMonStatsTxt, \1, nDifficulty)' if (os.environ.get('PF') is not None or pf) else r'pMonStatsTxt->wAiParam[\1][nDifficulty]'),x_)) for x_ in v_] for k_,v_ in axes.items()}
    sl=os.environ.get('SEEDLOC') and 'AI_Roll' in body+str(axes or '')
    if sl:
        def _sl(x): return x.replace('AI_RollPercentage(pUnit)','@QA@').replace('AI_RollPercentageB(pUnit)','@QB@').replace('AI_RollUnitSeed(pUnit)','AI_RollSeed(pSeed)')
        body='@PSB@'+_sl(body.lstrip('\n')); axes={k_:[_sl(x_) for x_ in v_] for k_,v_ in (axes or {}).items()}
        extra='inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)\n{\n    D2_ASSERT(pUnit);\n    return &pUnit->pSeed;\n}\n'+('' if 'SEED_RollLimitedRandomNumber(D2SeedStrc' in extra else RLIM)+extra
    body=body.strip('\n')+'\n'; _t=body+extra+str(axes or ''); roll='AI_Roll' in _t or 'RandomPathType' in _t
    if sl: rp=[0]; order=[o_[:i_]+'s'+o_[i_:] for o_ in order for i_ in range(len(o_)+1)]; ax_psb=['    D2SeedStrc* pSeed = &pUnit->pSeed;\n','    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);\n']
    if os.environ.get('RPL') and roll: rp=list(range(len(RP)-6,len(RP)))
    ax={'ORD':[''.join(LOC[c] for c in o) for o in order]}
    if sl: ax['PSB']=['']; ax['PSL']=ax_psb; ax['QA']=RQ; ax['QB']=RQ if '@QB@' in body+str(axes or '') else ['']
    if any('N' in o for o in order) or '@ND@' in str(axes): ax['ND']=NDS
    ali=os.environ.get('ALIAS')
    if ali:
        ax['UA']=['','D2UnitStrc* const& pUnit = pAiUnit;']; ax['GA']=['','D2GameStrc* const& pGame = pAiGame;'] if 'G' in ali else ['']; ax['TA']=['','D2UnitStrc* const& pTarget = pTickTarget;'] if 'T' in ali else ['']; ax['MA']=['','D2MonStatsTxt* const& pMonStatsTxt = pTickMonStatsTxt;'] if 'M' in ali else ['']
    if roll: ax['R']=R; ax['ST']=ST; ax['RP']=RP if rp is None else RPY if rp=='Y' else RPX if rp=='X' else [RP[i] for i in rp]
    _full='AI_RollSeed(' in body+extra+str(axes or '')
    if roll and rp is None and os.environ.get('RPX'): rp='X'; ax['RP']=RPX; ax['R']=[R[0]] if _full else ['']; ax['ST']=[ST[0]] if _full else ['']
    if (os.environ.get('RPL') or os.environ.get('RP1')) and roll: ax['R']=[R[0]]; ax['ST']=[ST[0]]
    if roll and os.environ.get('RPU'): rp='X'; ax['RP']=RPUF(); ax['R']=[R[0]] if _full else ['']; ax['ST']=[ST[0]] if _full else ['']
    if roll and os.environ.get('RPY'): rp='X'; ax['RP']=RPY; ax['R']=[R[0]] if _full else ['']; ax['ST']=[ST[0]] if _full else ['']
    ax.update(axes or {})
    txt=body+extra+''.join(ax['ORD'])+''.join(sum([list(v) for v in ax.values()],[])); need=set(needs.split())|{'unit','mon'}|({'assert'} if roll else set())
    for k,m in AUTO:
        if k in txt: need.add(m)
    ch=True
    while ch:
        ch=False
        for m in list(need):
            for d in DEP.get(m,[]):
                if d not in need: need.add(d); ch=True
    need.add('game' if 'pGame->frame' in txt or 'pGame->n' in txt else 'gamef')
    pre=''
    if pfn: pre+=PFH; ax['PF']=PF; ax['PRT']=['int','short']
    for k in ('tables','canspawn'):
        if k in need:
            i=Q[k].index('inline int '); pre+=Q[k][i:]
            ax.update({'VM':VM,'VS':VS} if k=='tables' else {'MW':MW})
    for hh in PRE: pre+=hh
    if 'aiparam' in need: need.add('aipstruct'); pre+=Q['aiparam']; ax['GP']=GP
    post=''
    if 'randpath' in need: post+=Q['randpath']; ax['FI']=['inline','__forceinline']
    if 'walkaway' in need: post+=Q['walkaway']
    need-={'aiparam','randpath','walkaway'}
    inc='#include "D2R/SkillLevel.h"\n' if 'skillrec' in need else ''
    h=inc+'#include <stdlib.h>\n' if re.search(r'\babs\(',txt) else inc;fw=set()
    for k in O:
        if k in need:
            t=Q[k] if k not in ('tables','canspawn') else Q[k][:Q[k].index('inline int ')]
            for f in('struct Game;\n','struct Unit;\n'):
                if f in t:
                    if f in fw: t=t.replace(f,'')
                    fw.add(f)
            h+=t
    B=pre+(ROLL if roll else '')+post+extra
    def alias(t,c):
        if not ali: return t
        for k_,n_,o_ in (('UA','pAiUnit','pUnit'),('GA','pAiGame','pGame')):
            if c.get(k_): h_,b_=t.split('\n{\n',1); t=re.sub(r'\b%s\b'%o_,n_,h_)+'\n{\n    '+ax[k_][1]+'\n'+b_
        for k_,n_,o_ in (('TA','pTickTarget','pTarget'),('MA','pTickMonStatsTxt','pMonStatsTxt')):
            if c.get(k_): t=re.sub(r'( %s)( = pAiTickParam->\w+;\n)'%o_,lambda m:' '+n_+m[2]+'    '+ax[k_][1]+'\n',t,count=1)
        return t
    def sub(s,c):
        if roll and 'AI_RollSeed(' not in body+extra and (rp=='X' or c.get('RP',0)>=2 and rp is None): s=s.replace(ROLL,'@RP@')
        for _ in range(4):
            for k,i in c.items():
                s=s.replace('@%s@'%k,ax[k][i])
        return s
    ks=list(ax); _on=dict((kv.split('=')[0],[int(q) for q in kv.split('=')[1].split('/')]) for kv in os.environ.get('ONLY','').split(',') if kv)
    C=list(itertools.product(*[[i for i in range(len(ax[k])) if k not in _on or i in _on[k]] for k in ks]))
    def okc(c):
        t=sub('@ORD@'+body,dict(zip(ks,c)))
        if 'pMonStatsTxt' in sig: return True
        return all(t.count(d)==1 for d,u in ((' nDifficulty = pAi','xxxx'),(' pMonStatsTxt = ','pMonStatsTxt->')) if u in t.replace(d,''))
    if os.environ.get('ONLY'):
        for kv in os.environ['ONLY'].split(','):
            k_,v_=kv.split('='); C=[c for c in C if str(c[ks.index(k_)]) in v_.split('/')] if k_ in ks else C
    if roll and rp is None:
        a_,b_,c_=ks.index('RP'),ks.index('R'),ks.index('ST'); C=[c for c in C if c[a_]<2 or (c[b_]==0 and c[c_]==0)]
    if len(C)<60000: C=[c for c in C if okc(c)]
    if okx: C=[c for c in C if okx(dict(zip(ks,c)))]
    tot=len(C)
    limit=int(os.environ.get('LIM',limit))
    if tot>limit: random.seed(seed); C=random.sample(C,limit)
    sg=re.sub(r'\bsub_%016X','Do',sig)
    d='/tmp/aip_%s'%va; os.makedirs(d,exist_ok=True); U=[]
    for w in range(4):
        f='%s/u%d.cpp'%(d,w)
        open(f,'w').write(h.replace('#include "D2Assert.h"','#include "/home/claude/iblis-2r/Source/Include/D2Assert.h"' if 0 else '#include "D2Assert.h"')+'\n'.join('namespace n%s {\n%s%s\n}'%('_'.join(map(str,c)),sub(B,dict(zip(ks,c))),alias(sg+'\n{\n'+sub('@ORD@',dict(zip(ks,c)))+sub(body,dict(zip(ks,c)))+'}',dict(zip(ks,c)))) for c in C[w::4]))
        e=dict(os.environ); e.pop('TMPDIR',None); U.append(subprocess.Popen([sys.executable,'/home/claude/s/gcmp.py',f,va,'100000','Do@'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,env=e))
    Rz=[];H='';err=''
    for p in U:
        o=p.communicate()[0]
        for l in o.splitlines():
            m=re.match(r'(\d+) (\d+) \?Do@n([\d_]+)@\S*(.*)',l)
            if m: Rz.append((int(m[1]),int(m[2]),m[3],m[4].strip()))
            elif l.startswith('original'): H=l
        if not H: err=o
    if not Rz: print(va,'ERR','\n'.join(sorted({re.sub(r'^.*?: error','error',l) for l in err.splitlines() if 'error' in l})[:6])); return   # SKIPERR
    Oz,N=int(H.split()[1]),int(H.split()[3]); Rz.sort(key=lambda r:(-r[0],abs(r[1]-Oz)))
    print('==',va,H,'combos',tot,'tried',len(Rz),'| best',Rz[0][0],Rz[0][1],'|',' | '.join('%s '%k+' '.join('%s'%max([r[0] for r in Rz if int(r[2].split('_')[j])==i] or [0]) for i in range(len(ax[k]))) for j,k in enumerate(ks) if len(ax[k])>1))
    seen=set(); best=None
    n=int(os.environ.get('NT',n))
    for r in Rz[:n]:
        c=dict(zip(ks,map(int,r[2].split('_'))))
        src=h+sub(B,c)+'\n// '+comment.strip().replace('\n','\n// ')+'\n// 0x%016X\n'%int(va,16)+alias((sig%int(va,16))+'\n{\n'+sub('@ORD@',c)+sub(body,c)+'}\n',c)
        q=va if best is None else None
        open('/home/claude/new/%s.cpp'%va,'w').write(src)
        o=subprocess.run([sys.executable,'/home/claude/s/many.py','60',va],capture_output=True,text=True).stdout
        m=re.search(r'(\d+) equal',o); sc=10**6 if ' EQUAL' in o.splitlines()[0] else 10**5 if 'INCONS' in o.splitlines()[0] else int(m[1]) if m else -1
        if best is None or sc>best[0]: best=(sc,src,o,c)
        if sc>=10**5: break
    open('/home/claude/new/%s.cpp'%va,'w').write(best[1]); print(best[3]); print(best[2] if show else best[2].splitlines()[0])
