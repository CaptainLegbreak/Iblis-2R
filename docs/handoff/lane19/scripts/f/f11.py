import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
FIND='''struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    char unk0x08[0x10];
    int nDistance;                          // 0x18
    char unk0x1C[0x54];
};
'''
F('1404AB780','AITHINK_Fn095_PantherJavelin: throws at a target within reach, and otherwise steps back, closes in or joins its kind.',['VTAMN','TVAMN','VTAmN','VtAMN','VtAmN','VTAMN'],'''
    D2UnitStrc* pSeen = sub_0000000140415470(pGame, pUnit, &nDistance, nullptr);
    if (nDistance < 8 && AI_RollPercentage(pUnit) < PARAM(3))
    {
        AITACTICS_WalkAwayFromTarget(pGame, pUnit, pTarget, 16, 1);
        return;
    }
    if (nDistance > PARAM(5) - 6 && AI_RollPercentage(pUnit) < PARAM(0))
    {
        sub_000000014042D400(pGame, pUnit, pTarget, 4, 0);
        return;
    }
@CD@''',extra=FIND+'''int sub_0000000140441280(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, D2AiFindArgsStrc* pSearch);   // 0x0000000140441280
// iblis: differs the fields read here
void sub_000000014042D400(void* pGame, void* pSource, D2UnitStrc* pUnit, unsigned char nFlag, unsigned short nArg5);   // 0x000000014042D400
''',seed=2,axes=dict(CD=['    if (pSeen && nDistance < pMonStatsTxt->wAiParam[5][nDifficulty])\n    {\n        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);\n            return;\n        }\n    }\n    else\n    {\n        D2AiFindArgsStrc tArgs;\n        tArgs.pResult = nullptr;\n        tArgs.nDistance = 0x7FFFFFFF;\n        sub_0000000140414A50(pGame, pUnit, &tArgs, &sub_0000000140441280, 1);\n        if (tArgs.pResult && tArgs.nDistance > pMonStatsTxt->wAiParam[2][nDifficulty])\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 7);\n            return;\n        }\n    }\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n', '    if (!pSeen || nDistance >= pMonStatsTxt->wAiParam[5][nDifficulty])\n    {\n        D2AiFindArgsStrc tArgs;\n        tArgs.pResult = nullptr;\n        tArgs.nDistance = 0x7FFFFFFF;\n        sub_0000000140414A50(pGame, pUnit, &tArgs, &sub_0000000140441280, 1);\n        if (tArgs.pResult && tArgs.nDistance > pMonStatsTxt->wAiParam[2][nDifficulty])\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 7);\n            return;\n        }\n        sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n        return;\n    }\n    if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])\n    {\n        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);\n        return;\n    }\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n', '    if (!pSeen || nDistance >= pMonStatsTxt->wAiParam[5][nDifficulty])\n    {\n        D2AiFindArgsStrc tArgs;\n        tArgs.pResult = nullptr;\n        tArgs.nDistance = 0x7FFFFFFF;\n        sub_0000000140414A50(pGame, pUnit, &tArgs, &sub_0000000140441280, 1);\n        if (tArgs.pResult && tArgs.nDistance > pMonStatsTxt->wAiParam[2][nDifficulty])\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 7);\n            return;\n        }\n    }\n    else\n    {\n        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);\n            return;\n        }\n    }\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n', '    if (pSeen && pMonStatsTxt->wAiParam[5][nDifficulty] > nDistance)\n    {\n        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);\n            return;\n        }\n    }\n    else\n    {\n        D2AiFindArgsStrc tArgs;\n        tArgs.pResult = nullptr;\n        tArgs.nDistance = 0x7FFFFFFF;\n        sub_0000000140414A50(pGame, pUnit, &tArgs, &sub_0000000140441280, 1);\n        if (tArgs.pResult && tArgs.nDistance > pMonStatsTxt->wAiParam[2][nDifficulty])\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 7);\n            return;\n        }\n    }\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n', '    const int nReach = pMonStatsTxt->wAiParam[5][nDifficulty];\n    if (pSeen && nDistance < nReach)\n    {\n        if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])\n        {\n            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);\n            return;\n        }\n    }\n    else\n    {\n        D2AiFindArgsStrc tArgs;\n        tArgs.pResult = nullptr;\n        tArgs.nDistance = 0x7FFFFFFF;\n        sub_0000000140414A50(pGame, pUnit, &tArgs, &sub_0000000140441280, 1);\n        if (tArgs.pResult && tArgs.nDistance > pMonStatsTxt->wAiParam[2][nDifficulty])\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 7);\n            return;\n        }\n    }\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n', '    if (pSeen)\n    {\n        const int nReach = pMonStatsTxt->wAiParam[5][nDifficulty];\n        if (nDistance < nReach)\n        {\n            if (AI_RollPercentage(pUnit) < pMonStatsTxt->wAiParam[1][nDifficulty])\n            {\n                AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pSeen);\n                return;\n            }\n            goto lStall;\n        }\n    }\n    {\n        D2AiFindArgsStrc tArgs;\n        tArgs.pResult = nullptr;\n        tArgs.nDistance = 0x7FFFFFFF;\n        sub_0000000140414A50(pGame, pUnit, &tArgs, &sub_0000000140441280, 1);\n        if (tArgs.pResult && tArgs.nDistance > pMonStatsTxt->wAiParam[2][nDifficulty])\n        {\n            AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, tArgs.pResult, 7);\n            return;\n        }\n    }\nlStall:\n    sub_000000014042C5B0(pGame, pUnit, pMonStatsTxt->wAiParam[4][nDifficulty]);\n']))
F('1404AC070','A roaming archer: strikes in combat, and otherwise shoots with its second skill, closes in or circles about its target.',['DCTAMN','DCTANM','TDCAMN','DTCAMN'],'''
    pUnit->dwFlags |= 0xE;
    if (bCombat)
    {
        if (AI_RollPercentage(pUnit) < PARAM(0))
        {
            AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
            return;
        }
        IDLE(PARAM(1));
        return;
    }
    if (pMonStatsTxt->nSkill[1] >= 0 && sub_00000001404134B0(pUnit, pTarget) && nDistance < PARAM(2) && nDistance > 5 && AI_RollPercentage(pUnit) < PARAM(3))
    {
        AITACTICS_UseSkill(pGame, pUnit, pMonStatsTxt->nSkillMode[1], pMonStatsTxt->nSkill[1], pTarget, 0, 0);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(4))
    {
        AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pTarget, 0);
        return;
    }
    if (AI_RollPercentage(pUnit) < PARAM(5))
    {
        sub_000000014042D620(pGame, pUnit, pTarget, 2, 4, 0);
        return;
    }
    IDLE(PARAM(6));
''',extra='int sub_00000001404134B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404134B0\n')
SPAWN='''struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    unsigned int n20;                       // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short n30;                     // 0x30
    void* p38;                              // 0x38
};
void* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
inline D2ActiveRoomStrc* UNITS_GetRoomAt(D2UnitStrc* pUnit, int nX, int nY)
{
@GR@}
inline D2UnitStrc* D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 t;
@SA@
    return (D2UnitStrc*)Spawn(&t);
}
'''
SA=['''    t.pGame = pGame;
    t.pRoom = pRoom;
    t.p10 = nullptr;
    t.n18 = nMonsterId;
    t.n1C = nMode;
    t.n20 = 0;
    t.nX = nX;
    t.nY = nY;
    t.n2C = n2C;
    t.n30 = nFlags;
    t.p38 = nullptr;''','''    t.p38 = nullptr;
    t.n20 = 0;
    t.n18 = nMonsterId;
    t.n1C = nMode;
    t.pRoom = pRoom;
    t.pGame = pGame;
    t.n2C = n2C;
    t.p10 = nullptr;
    t.n30 = nFlags;
    t.nX = nX;
    t.nY = nY;''']
import random
_L=dict(g='    t.pGame = pGame;',r='    t.pRoom = pRoom;',p='    t.p10 = nullptr;',i='    t.n18 = nMonsterId;',m='    t.n1C = nMode;',z='    t.n20 = 0;',x='    t.nX = nX;',y='    t.nY = nY;',c='    t.n2C = n2C;',f='    t.n30 = nFlags;',e='    t.p38 = nullptr;')
_o='ezimrgcpfxy'; _P=['ezcimrgpfxy',_o]
for a in range(11):
    for b in range(11):
        l=list(_o); k=l.pop(a); l.insert(b,k)
        if ''.join(l) not in _P: _P.append(''.join(l))
random.seed(3)
for _ in range(120):
    l=list(_o); random.shuffle(l); _P.append(''.join(l))
SA=['\n'.join(_L[c] for c in o) for o in _P]
GR=['    return COLLISION_GetRoomBySubTileCoordinates(UNITS_GetRoom(pUnit), nX, nY);\n','    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);\n    return COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);\n']
F('1404A68B0','AITHINK_Fn066_SandMaggotQueen: strains, lays a maggot behind it, and rests, until its brood is spent.',['KMN','MKN','KNM','NKM','MNK','NMK'],'''
    if (pAiControl->dwAiParam[2])
    {
        IDLE(25 * PARAM(1));
        pAiControl->dwAiParam[2] = 0;
        return;
    }
    if (!pAiControl->dwAiParam[1])
    {
        if (pAiControl->dwAiParam[0] < PARAM(0))
        {
            sub_000000014042D4A0(pGame, pUnit, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit)@DA@);
            sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(1));
            pAiControl->dwAiParam[1] = 1;
        }
        return;
    }
    @DV@
    MONSTERS_GetMinionSpawnInfo(pUnit, &nMonsterId, &nX, &nY, &nSpawnMode, 0, &sub_000000014033A510);
    D2ActiveRoomStrc* pRoom = @RM@;
    if (pRoom)
    {
        D2UnitStrc* pMaggot = D2GAME_SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, nSpawnMode, 2, 0x42);
        if (pMaggot)
        {
            pMaggot->dwFlags |= 0x4000000;
            ++pAiControl->dwAiParam[0];
        }
    }
    sub_000000014042C680((Game*)pGame, (Unit*)pUnit, PARAM(1));
    pAiControl->dwAiParam[1] = 0;
    pAiControl->dwAiParam[2] = 1;
''',extra=SPAWN+'''int sub_000000014033A510(D2UnitStrc* pUnit);   // 0x000000014033A510
// iblis: differs the same record under this unit's type name, so that it fits the callback's type
void MONSTERS_GetMinionSpawnInfo(D2UnitStrc* pUnit, int* pMonsterId, int* pX, int* pY, int* pSpawnMode, int nZero, int (*pfnGetClass)(D2UnitStrc*));   // 0x0000000140298160
void sub_000000014042D4A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY@DP@);   // 0x000000014042D4A0
''',needs='room mode',axes=dict(SA=SA,GR=GR,RM=['UNITS_GetRoomAt(pUnit, nX, nY)'],DA=[''],DP=[''],DV=['int nSpawnMode;\n    int nMonsterId;\n    int nX;\n    int nY;','int nX;\n    int nY;\n    int nMonsterId;\n    int nSpawnMode;']))
