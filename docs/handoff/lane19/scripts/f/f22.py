import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
import aip,os
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
RBS=[]
if os.environ.get('RBX'):
    RBS=[]
    for x in RPX:
        RBS.append(x.split('inline int AI_RollPercentage')[0].replace('AI_RollUnitSeed','AI_RollUnitSeedB')+'inline int AI_RollPercentageB(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeedB(pUnit) % 100;\n}\n')
M0='''    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(2));
        return;
    }
    if (AI_RollPercentageB(pUnit) < PARAM(1))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;
    }
    IDLE(PARAM(3));'''
MAINS=[M0.strip("\n"),'    const int nRoll = AI_RollPercentage(pUnit);\n'+M0.replace('AI_RollPercentageB(pUnit)','nRoll').replace('AI_RollPercentage(pUnit)','nRoll'),'    const unsigned int nRoll = AI_RollUnitSeed(pUnit);\n'+M0.replace('AI_RollPercentageB(pUnit)','(int)(nRoll % 100)').replace('AI_RollPercentage(pUnit)','(int)(nRoll % 100)'),M0.replace('AI_RollPercentageB(pUnit)','(int)(AI_RollUnitSeed(pUnit) % 100)').replace('AI_RollPercentage(pUnit)','(int)(AI_RollUnitSeed(pUnit) % 100)')]
for a in ('    D2_ASSERT(pUnit);\n',''):
    for e in R:
        for st in ST:
            RBS.append('inline int AI_RollPercentageB(D2UnitStrc* pUnit)\n{\n'+a+(e+st).replace('pSeed->','pUnit->pSeed.').replace('*pSeed','pUnit->pSeed')+'    return (unsigned int)nSeed % 100;\n}\n')
RBS.append('inline int AI_RollPercentageB(D2UnitStrc* pUnit)\n{\n    return AI_RollPercentage(pUnit);\n}\n')
RBS.append('inline int AI_RollPercentageB(D2UnitStrc* pUnit)\n{\n    return AI_RollUnitSeed(pUnit) % 100;\n}\n')
F('1404A8F20','AITHINK_Fn075_QuillMother: when it is getting hit sends its target on to its group and goes for it; otherwise attacks, walks up or stalls by chance.',['CTMAN','CTMNA','CTAMN','CTANM'],'''
    if (AIUTIL_IsGettingHit(pUnit))
    {
        AIGENERAL_SendTarget(pGame, pUnit, pTarget);
        @A1@
    }
@MAIN@
''',axes=dict(MAIN=MAINS,RB=RBS,A1=['''if (bCombat)
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;''','''if (bCombat)
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        else
            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 7);
        return;'''],TY=['tCommand.nTargetType = UNITS_GetType(pTarget);\n    tCommand.y = UNITS_GetGUID(pTarget);'],TYX=['int nType = 6;\n        if (pTarget)\n            nType = pTarget->dwUnitType;\n        tCommand.nTargetType = nType;\n        tCommand.y = UNITS_GetGUID(pTarget);'],GG=['int','unsigned int'],GT=['    if (!pUnit)\n        return 6;\n    return pUnit->dwUnitType;','    return pUnit ? pUnit->dwUnitType : 6;'],GH=['    if (!pUnit)\n        return -1;\n    return pUnit->dwUnitId;','    return pUnit ? pUnit->dwUnitId : -1;']),
 extra='''@RB@inline int UNITS_GetType(D2UnitStrc* pUnit)
{
@GT@
}
inline @GG@ UNITS_GetGUID(D2UnitStrc* pUnit)
{
@GH@
}
inline void AIGENERAL_SendTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    AiCommand tCommand;
    tCommand.nCommand = 1;
    @TY@
    sub_00000001403399D0(pGame, pUnit, &tCommand);
}
''',needs='command',limit=1600)
if not W or '1404A5960' in W:
    aip.Q['unit']=aip.Q['unit'].replace('''    struct D2UnitStrc* pTargetUnit;         // 0x70
''','''    struct D2UnitStrc* pTargetUnit;         // 0x70
    char unk0x78[0x80 - 0x78];
    float fDirection;                       // 0x80
    float fNewDirection;                    // 0x84
''')
    F('1404A5960','AITHINK_Fn063_GargoyleTrap: turns to its target along one axis and, when lined up with it in reach, shoots at a chance; waits after each shot.',['DTANMK','DATNMK','DTAMNK','DTAMKN'],'''
    if (pAiControl->dwAiParam[0] > 0)
    {
        IDLE(pAiControl->dwAiParam[0]);
        pAiControl->dwAiParam[0] = 0;
        return;
    }
    sub_000000014027EC60(pUnit, pTarget);
    const int nTargetX = CLIENTS_GetUnitX(pTarget);
    const int nTargetY = CLIENTS_GetUnitY(pTarget);
    const int nUnitX = CLIENTS_GetUnitX(pUnit);
    const int nUnitY = CLIENTS_GetUnitY(pUnit);
@DI@
    UNITS_SetDirection(pUnit, gnDirections_141734044[gnDirections_14171F8E0[nDirection]]);
    if ((@DX@ < 6 || @DY@ < 6) && pMonStatsTxt->nSkill[0] >= 0 && nDistance < PARAM(0) && AI_RollPercentage(pUnit) < PARAM(1))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], pTarget, 0, 0);
        pAiControl->dwAiParam[0] = PARAM(2);
        return;
    }
    IDLE(PARAM(3));
''',axes=dict(DX=['nDeltaX','abs(nTargetX - nUnitX)'],DY=['nDeltaY','abs(nTargetY - nUnitY)'],DI=['''    const int nDeltaX = abs(nTargetX - nUnitX);
    const int nDeltaY = abs(nTargetY - nUnitY);
    int nX = nTargetX;
    int nY = nTargetY;
    if (nDeltaX < nDeltaY)
        nX = nUnitX;
    else
        nY = nUnitY;
    const unsigned char nDirection = sub_0000000140281230(pUnit, nX, nY);''','''    int nX = nTargetX;
    int nY = nTargetY;
    if (abs(nTargetX - nUnitX) < abs(nTargetY - nUnitY))
        nX = nUnitX;
    else
        nY = nUnitY;
    const unsigned char nDirection = sub_0000000140281230(pUnit, nX, nY);'''],FD=['    const float fDirection = (float)(nDirection & 0x3F);','    const float fDirection = (float)(int)(unsigned char)(nDirection & 0x3F);']),okx=lambda c:c['DX']==c['DY']==c['DI'],
 extra='''void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014027EC60
// iblis: differs its own unit names its parameters after this address; they are units
unsigned char sub_0000000140281230(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140281230
extern const unsigned char gnDirections_14171F8E0[256];   // 0x000000014171F8E0
extern const unsigned char gnDirections_141734044[8];   // 0x0000000141734044
inline void UNITS_SetDirection(D2UnitStrc* pUnit, unsigned char nDirection)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2PathStrc* pPath = pUnit->pPath;
    if (pPath)
    {
@FD@
        pPath->fDirection = fDirection;
        pPath->fNewDirection = fDirection;
    }
}
''',needs='',limit=1600)
