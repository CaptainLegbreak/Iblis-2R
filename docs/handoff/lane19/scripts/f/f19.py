import sys; sys.path.insert(0,'/home/claude/s')
from aip import *
W=sys.argv[1:]
def F(va,*a,**k):
    if not W or va in W: FN(va,*a,**k)
CB='''
struct FindContext_140493440
{
    char unk0x00[0x18];
    int nRange;                             // 0x18
    char unk0x1C[0x68 - 0x1C];
};
D2UnitStrc* sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
// iblis: differs this caller uses the unit it returns in rax
bool sub_0000000140280D90(D2UnitStrc* pUnit);   // 0x0000000140280D90
int sub_0000000140283680(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nFlags, int* pExtra);   // 0x0000000140283680
D2UnitStrc* sub_00000001404933F0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404933F0
int sub_000000014042CD00(void* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, unsigned char nSteps, int nFlag);   // 0x000000014042CD00
'''
import aip
if not W or '140493440' in W:
    aip.Q['findcb']=CB
    F('140493440','Follower: attacks beside its target, uses skill 300 on or walks to a unit it finds in reach, otherwise keeps near its target or stalls.',['TMDN','TMDNC','TDMN','MTDN','TDNM'],'''
    if (pTarget && @B@)
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        return;
    }
    @S@
''',axes=dict(B=['pAiTickParam->bCombat','bCombat'],S=['''if (!sub_0000000140280D90(pUnit))
    {
        FindContext_140493440 tContext;
        tContext.nRange = 25;
        D2UnitStrc* pFound = sub_0000000140414A50(pGame, pUnit, &tContext, (void*)sub_00000001404933F0, 1);
        if (pFound)
        {
            if (sub_0000000140283680(pUnit, pFound, 0, nullptr))
                AITACTICS_UseSkill(pGame, pUnit, 8, 300, pFound, 0, 0);
            else
                AITACTICS_WalkToTargetUnitWithFlags(pGame, pUnit, pFound, 0);
            return;
        }
    }
    if (nDistance < PARAM(0))
        sub_000000014042CD00(pGame, pUnit, pTarget, (unsigned char)PARAM(1), 0);
    else
        IDLE(25);''']),okx=lambda c:(c['B']==1)==(c['ORD']==1),needs='walkf useskill')
QS='''struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char unk0x04[0x2C - 0x04];
    unsigned int nMonsterId;                // 0x02C
    char unk0x30;                           // 0x030
    unsigned char exitHandled;                // 0x031
    char unk0x32[0x310 - 0x32];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
'''
SIG2='void sub_%016X(D2GameStrc* pGame, D2UnitStrc* pUnit)'
QH='''inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (D2QuestDataStrc* pQuestData = pGame->pQuestControl->pLastQuest; pQuestData; pQuestData = pQuestData->next)
    {
        if (pQuestData->id == nQuest)
            return pQuestData;
    }
    return nullptr;
}
@G2@
inline void DUNGEON_SetRoomFlag(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
        pRoom->data->dwFlags |= 0x400000;
}
'''
G2=['''inline int QUESTS_IsReady(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
    if (!pQuestData || !pQuestData->exitHandled)
        return 0;
    return QUESTS_GetQuestData(pGame, 35)->nMonsterId == 0;
}''','''inline int QUESTS_IsReady(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
    if (!pQuestData || !pQuestData->exitHandled)
        return 0;
    pQuestData = QUESTS_GetQuestData(pGame, 35);
    return pQuestData->nMonsterId == 0;
}''','''inline int QUESTS_IsReady(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 35);
    if (!pQuestData || !pQuestData->exitHandled)
        return 0;
    D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest;
    while (pQuest->id != 35)
    {
        pQuest = pQuest->next;
        if (!pQuest)
            break;
    }
    return pQuest->nMonsterId == 0;
}''']
if not W or '140491320' in W:
    for k in ('gamef','game'): aip.Q[k]='''struct D2QuestInfoStrc;
struct D2GameStrc
{
    char unk0x00[0x21D8];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
'''
    aip.Q['room']=QS+'D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0\n'
    aip.Q['gamef']='struct D2GameStrc;\n'
    F('140491320','Uses skill 302 where it stands and marks its room, once quest 35 allows it and the unit lacks state 146; otherwise stalls.',[''],'''
    @S@
''',axes=dict(G2=G2,S=['''if (!QUESTS_IsReady(pGame) || STATES_CheckState(pUnit, 146))
    {
        IDLE(25);
        return;
    }
    DUNGEON_SetRoomFlag(UNITS_GetRoom(pUnit));
    AITACTICS_UseSkill(pGame, pUnit, 4, 302, nullptr, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit));''','''if (QUESTS_IsReady(pGame) && !STATES_CheckState(pUnit, 146))
    {
        DUNGEON_SetRoomFlag(UNITS_GetRoom(pUnit));
        AITACTICS_UseSkill(pGame, pUnit, 4, 302, nullptr, CLIENTS_GetUnitX(pUnit), CLIENTS_GetUnitY(pUnit));
        return;
    }
    IDLE(25);''']),PRE=[aip.H_STATE,QH],sig=SIG2,needs="tables")
