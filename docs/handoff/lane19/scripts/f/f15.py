import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
import re
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
_f=open('/home/claude/s/f/f11.py').read(); exec(_f[_f.index("SPAWN='''"):_f.index("F('1404A68B0'")])
Q['tables']=Q['tables'].replace('inline D2DataTablesStrc* DATATBLS','__forceinline D2DataTablesStrc* DATATBLS')
for _k in ('unit','mode','hit'): Q[_k]=Q[_k].replace('dwMode','mode')
Q['unit']=Q['unit'].replace('int mode;  ','int mode;    ')
Q['event']+='''struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x38 - 0x01];
    UnitEvent* pNext;                       // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
'''
H_BITS=H_STATE[:H_STATE.index('__forceinline int STATES_CheckState')]
FREE='''inline void EVENT_FreeThinkEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    UnitEvent* pEvent = pUnit->pLinkedUnits;
    while (pEvent)
    {
        UnitEvent* pNext = pEvent->pNext;
        if (pEvent->type == 2)
            sub_0000000140335020(pGame, pEvent);
        pEvent = pNext;
    }
}
// Thinks again after so many frames.
@IF@ void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    EVENT_FreeThinkEvents(pGame, pUnit);
    EVENT_SetEvent((Game*)pGame, (Unit*)pUnit, 2, pGame->frame + nFrames, 0, 0, 0);
}
@IF@ void AITACTICS_IdleInNeutralMode(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    if (!pUnit || pUnit->mode != 1)
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 1, pUnit);
    AITACTICS_Idle(pGame, pUnit, nFrames);
}
'''
F('1404A90B0','AITHINK_Fn076_EvilHole: opens when its target comes near and then sends out its spawn at intervals until all are out.',['DKMN','DMKN','DKNM','DMNK'],'''@MO@
    if (pAiControl->dwAiParam[0] <= 0)
    {
        pAiControl->dwAiParam[0] = PARAM(1) + pGame->frame;
        pAiControl->dwAiParam[1] = PARAM(0);
    }
    if (nMode == 1)
    {
        if (nDistance > 5)
        {
            AITACTICS_IdleInNeutralMode(pGame, pUnit, 5);
            return;
        }
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 10, 0, 0);
        AITACTICS_Idle(pGame, pUnit, 20);
        return;
    }
    if (nMode == 10)
    {
        AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 11, 0, 0);
        AITACTICS_Idle(pGame, pUnit, 20);
        return;
    }
    if (nMode == 11 && pAiControl->dwAiParam[1] > 0)
    {
        if (pGame->frame > pAiControl->dwAiParam[0])
        {
            pAiControl->dwAiParam[0] = PARAM(1) + pGame->frame;
            @DV@
            MONSTERS_GetMinionSpawnInfo(pUnit, &nMonsterId, &nX, &nY, &nSpawnMode, 0, nullptr);
            D2ActiveRoomStrc* pRoom = UNITS_GetRoomAt(pUnit, nX, nY);
            if (pRoom)
            {
                D2UnitStrc* pMonster = D2GAME_SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, nSpawnMode, 2, 0x42);
                if (pMonster)
                {
                    --pAiControl->dwAiParam[1];
                    pMonster->dwFlags |= 0x4020000;
                    if (pUnit && pUnit->dwClassId == 0x2C7)
                    {
                        EnableState(pMonster, 184);
                        UNITS_SetOverlay(pMonster, 202);
                    }
                }
            }
        }
        sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(1));
        return;
    }
    AITACTICS_ChangeModeAndTargetCoordinates(pGame, pUnit, 0, 0, 0);
''',extra=SPAWN+'''void MONSTERS_GetMinionSpawnInfo(D2UnitStrc* pUnit, int* pMonsterId, int* pX, int* pY, int* pSpawnMode, int nZero, int (*pfnGetClass)(D2UnitStrc*));   // 0x0000000140298160
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay);   // 0x0000000140281300
// iblis: differs its third parameter is unused, and the callers in this build leave r8 unset
'''+FREE,needs='room mode event states tables attack attackxy wait2 assert game',PRE=(H_BITS,H_ENABLE0,H_ENABLE),limit=1000,axes=dict(IF=['inline','__forceinline'],SA=SA[:40],GR=GR,MO=['    int nMode = 0;\n    if (pUnit)\n        nMode = pUnit->mode;'],DV=['int nSpawnMode;\n            int nMonsterId;\n            int nX;\n            int nY;','int nX;\n            int nY;\n            int nMonsterId;\n            int nSpawnMode;']))
Q['unitxy']=Q['unitxy'].replace('inline int CLIENTS','__forceinline int CLIENTS')
SETPOS='''inline void UNITS_SetTargetPosition(D2UnitStrc* pUnit, int nX, int nY)
{
@TP@
}
extern const unsigned char g_0000000141728C80[256];   // 0x0000000141728C80
extern const int g_0000000141734050[8][8];   // 0x0000000141734050
inline int Next(int nLast, int nDirection) { return g_0000000141734050[g_0000000141728C80[nDirection] % 8][nLast % 8]; }
inline int Next2(unsigned long long nTo, int nLast) { return g_0000000141734050[nTo % 8][nLast % 8]; }
inline int Next3(int nFrom, int nTo) { return g_0000000141734050[nTo][nFrom]; }
struct TurretOffset { int nX, nY; };
extern const TurretOffset g_0000000141734170[8];   // 0x0000000141734170
void sub_000000014027EC60(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014027EC60
unsigned char sub_0000000140281230(D2UnitStrc* pUnit, int nX, int nY);   // 0x0000000140281230
'''
Q['unit']=Q['unit'].replace('''    char unk0x08[0x70 - 0x08];
    struct D2UnitStrc* pTargetUnit; ''','''    char unk0x08[0x10 - 0x08];
    unsigned short nTargetX;                // 0x10
    unsigned short nTargetY;                // 0x12
    char unk0x14[0x70 - 0x14];
    struct D2UnitStrc* pTargetUnit; ''')
F('1404AADE0','AITHINK_Fn094_DesertTurret: sweeps its fire over the eight directions about its target, in bursts with a rest between.',['NDTMK','DNTMK','DTNMK','MNDTK','KDTMN'],'''
    if (pMonStatsTxt->nSkill[0] >= 0 && !pAiControl->dwAiParam[0])
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, 0, 0);
        pAiControl->dwAiParam[2] = 0;
        pAiControl->dwAiParam[0] = pGame->frame;
        return;
    }
    if (pGame->frame < pAiControl->dwAiParam[0])
    {
        IDLE(10);
        return;
    }
    if (nDistance > PARAM(3))
    {
        if (pAiControl->dwAiParam[1] > 0)
            --pAiControl->dwAiParam[1];
        IDLE(15);
        return;
    }
    @XY@
    const int nDirection = sub_0000000140281230(pUnit, nTargetX, nTargetY);
    @IX@
    @SP@
    @OF@
    sub_000000014027EC60(pUnit, pTarget);
    if (pMonStatsTxt->nSkill[0] >= 0 && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], pTarget, nX, nY)
        && sub_0000000140493780(pGame, pUnit, pMonStatsTxt->nSkill[0], pTarget, @XY2@))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[0], pMonStatsTxt->nSkill[0], nullptr, nX, nY);
        UNITS_SetTargetPosition(pUnit, nX, nY);
        ++pAiControl->dwAiParam[1];
        if (pAiControl->dwAiParam[1] > PARAM(1))
        {
            @RE@
        }
        else
        {
            pAiControl->dwAiParam[0] = pGame->frame + PARAM(0);
        }
        return;
    }
    if (pAiControl->dwAiParam[1] > 0)
        --pAiControl->dwAiParam[1];
    IDLE(10);
''',needs='game unitxy place assert',extra=SETPOS,limit=1200,axes=dict(
 TP=['''    if (pUnit->dwUnitType != 5 && pUnit->pPath)
    {
        pUnit->pPath->nTargetX = nX;
        pUnit->pPath->nTargetY = nY;
        pUnit->pPath->pTargetUnit = nullptr;
    }''','''    D2_ASSERT(pUnit->dwUnitType != 5);
    if (pUnit->pPath)
    {
        pUnit->pPath->nTargetX = nX;
        pUnit->pPath->nTargetY = nY;
        pUnit->pPath->pTargetUnit = nullptr;
    }''','''    D2_ASSERT(pUnit->dwUnitType != 5);
    D2PathStrc* pPath = pUnit->pPath;
    if (pPath)
    {
        pPath->nTargetX = nX;
        pPath->nTargetY = nY;
        pPath->pTargetUnit = nullptr;
    }'''],
 XY=['''const int nTargetX = CLIENTS_GetUnitX(pTarget);
    const int nTargetY = CLIENTS_GetUnitY(pTarget);
    const int nUnitX = CLIENTS_GetUnitX(pUnit);
    const int nUnitY = CLIENTS_GetUnitY(pUnit);''','''const int nTargetX = CLIENTS_GetUnitX(pTarget);
    const int nTargetY = CLIENTS_GetUnitY(pTarget);
    int nX = CLIENTS_GetUnitX(pUnit);
    int nY = CLIENTS_GetUnitY(pUnit);'''],
 IX=['const unsigned long long nRow = 8 * (g_0000000141728C80[nDirection] & 7);\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'unsigned long long nRow = g_0000000141728C80[nDirection] % 8;\n    nRow *= 8;\n    nRow += pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow];', 'unsigned long long nRow = g_0000000141728C80[nDirection] % 8;\n    nRow <<= 3;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'const int* pRow = &g_0000000141734050[0][8 * (unsigned long long)(g_0000000141728C80[nDirection] % 8)];\n    pAiControl->dwAiParam[2] = pRow[pAiControl->dwAiParam[2] % 8];', 'const unsigned long long nTo = (unsigned long long)g_0000000141728C80[nDirection] * 8 & 56;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nTo + pAiControl->dwAiParam[2] % 8];', 'const unsigned long long nTo = (unsigned long long)(g_0000000141728C80[nDirection] & 7) << 3;\n    const unsigned long long nFrom = pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nFrom + nTo];', 'const long long nRow = 8 * (g_0000000141728C80[nDirection] & 7);\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'long long nRow = g_0000000141728C80[nDirection] % 8;\n    nRow *= 8;\n    nRow += pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow];', 'long long nRow = g_0000000141728C80[nDirection] % 8;\n    nRow <<= 3;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'const int* pRow = &g_0000000141734050[0][8 * (long long)(g_0000000141728C80[nDirection] % 8)];\n    pAiControl->dwAiParam[2] = pRow[pAiControl->dwAiParam[2] % 8];', 'const long long nTo = (long long)g_0000000141728C80[nDirection] * 8 & 56;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nTo + pAiControl->dwAiParam[2] % 8];', 'const long long nTo = (long long)(g_0000000141728C80[nDirection] & 7) << 3;\n    const long long nFrom = pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nFrom + nTo];', 'const int nRow = 8 * (g_0000000141728C80[nDirection] & 7);\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'int nRow = g_0000000141728C80[nDirection] % 8;\n    nRow *= 8;\n    nRow += pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow];', 'int nRow = g_0000000141728C80[nDirection] % 8;\n    nRow <<= 3;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'const int* pRow = &g_0000000141734050[0][8 * (int)(g_0000000141728C80[nDirection] % 8)];\n    pAiControl->dwAiParam[2] = pRow[pAiControl->dwAiParam[2] % 8];', 'const int nTo = (int)g_0000000141728C80[nDirection] * 8 & 56;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nTo + pAiControl->dwAiParam[2] % 8];', 'const int nTo = (int)(g_0000000141728C80[nDirection] & 7) << 3;\n    const int nFrom = pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nFrom + nTo];', 'const unsigned int nRow = 8 * (g_0000000141728C80[nDirection] & 7);\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'unsigned int nRow = g_0000000141728C80[nDirection] % 8;\n    nRow *= 8;\n    nRow += pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow];', 'unsigned int nRow = g_0000000141728C80[nDirection] % 8;\n    nRow <<= 3;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nRow + pAiControl->dwAiParam[2] % 8];', 'const int* pRow = &g_0000000141734050[0][8 * (unsigned int)(g_0000000141728C80[nDirection] % 8)];\n    pAiControl->dwAiParam[2] = pRow[pAiControl->dwAiParam[2] % 8];', 'const unsigned int nTo = (unsigned int)g_0000000141728C80[nDirection] * 8 & 56;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nTo + pAiControl->dwAiParam[2] % 8];', 'const unsigned int nTo = (unsigned int)(g_0000000141728C80[nDirection] & 7) << 3;\n    const unsigned int nFrom = pAiControl->dwAiParam[2] % 8;\n    pAiControl->dwAiParam[2] = g_0000000141734050[0][nFrom + nTo];', 'pAiControl->dwAiParam[2] = Next(pAiControl->dwAiParam[2], nDirection);', 'pAiControl->dwAiParam[2] = Next2(g_0000000141728C80[nDirection], pAiControl->dwAiParam[2]);', 'pAiControl->dwAiParam[2] = Next3(pAiControl->dwAiParam[2] % 8, g_0000000141728C80[nDirection] % 8);'],
 SP=['const int nSpread = PARAM(4);','int nSpread = PARAM(4);\n    nSpread += 0;'][:1],
 OF=['const int nX = nUnitX + nSpread * g_0000000141734170[pAiControl->dwAiParam[2]].nX;\n    const int nY = nUnitY + nSpread * g_0000000141734170[pAiControl->dwAiParam[2]].nY;','nX += nSpread * g_0000000141734170[pAiControl->dwAiParam[2]].nX;\n    nY += nSpread * g_0000000141734170[pAiControl->dwAiParam[2]].nY;'],
 XY2=['CLIENTS_GetUnitX(pTarget), CLIENTS_GetUnitY(pTarget)'],
 RE=['pAiControl->dwAiParam[1] = 0;\n            pAiControl->dwAiParam[0] = pGame->frame + PARAM(2);','pAiControl->dwAiParam[0] = pGame->frame + PARAM(2);\n            pAiControl->dwAiParam[1] = 0;']),okx=lambda c:c['XY']==c['OF'])
