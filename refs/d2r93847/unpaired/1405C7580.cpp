// Baal's walk to the Worldstone stairs. From Iblis-Codex's AITHINK_Fn138_BaalToStairs (AiThink4.cpp); D2R
// drops the unused first field of the search argument and wakes the stairs object after Baal leaves.
struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc;

struct D2MonStatsTxt
{
    char _unk0x00[0x90];
    short wAiParam[8][3];                            // +0x90
};

struct D2AiTickParamStrc
{
    char _unk0x00[0x28];
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
    char _unk0x30[0x8];
    unsigned char nDifficulty;                       // +0x38
};

struct D2ObjectsTxt
{
    char _unk0x00[0x9C];
    unsigned int dwFrameCnt1;                        // +0x9C
};

struct D2BaalToStairsAiCallbackArgStrc
{
    int unused0x00[8];
    int nMaxDistance;                                // +0x20
    int unused0x24[19];
};

typedef int(*AITARGETTEST)(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pArg);

D2UnitStrc* sub_0000000140596340(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg, AITARGETTEST pfTest, int nMode);   // 0x0000000140596340
int sub_00000001405CA680(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pArg);   // 0x00000001405CA680
int DRLG_UnitEdgeDistance(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x0000000140324FC0
void sub_0000000140546DD0(D2GameStrc* pGame);   // 0x0000000140546DD0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
void D2Common_10153(D2DynamicPathStrc* pPath);   // 0x0000000140342B40
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkill);   // 0x000000014048B890
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void sub_00000001402EF4D0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001402EF4D0
void UNITS_FreeCollisionPath(D2UnitStrc* pUnit);   // 0x0000000140348B00
void UNITROOM_RemoveUnitFromRoom(D2UnitStrc* hUnit);   // 0x000000014038EFE0
void sub_000000014048FAA0_RemoveAndFreeUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FAA0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void sub_00000001404A7270_SetVelocity(D2UnitStrc* pUnit, int nPathType, int nVelocityBonus, unsigned char nDistance);   // 0x00000001404A7270
int sub_00000001404A86D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001404A86D0
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10

// 0x00000001405C7580
void AITHINK_Fn138_BaalToStairs(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    D2BaalToStairsAiCallbackArgStrc arg;
    arg.nMaxDistance = 25;
    D2UnitStrc* pTarget = sub_0000000140596340(pGame, pUnit, &arg, sub_00000001405CA680, 1);
    if (pTarget)
    {
        if (DRLG_UnitEdgeDistance(pUnit, pTarget) < pMonStatsTxt->wAiParam[0][nDifficulty])
        {
            sub_0000000140546DD0(pGame);
            STATES_ToggleState(pUnit, 146, 1);
            D2Common_10153(sub_000000014034AE80(pUnit));
            EVENT_DeleteEvent(pGame, pUnit, 2, 0);
            const int nUnitId = UNITS_GetUnitId(pUnit, "D2Game\\src\\Ai\\AiThink4.cpp", 6362);
            const int nUnitType = UNITS_GetUnitType(pUnit);
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
            sub_00000001402EF4D0(pRoom, nUnitType, nUnitId);
            UNITS_FreeCollisionPath(pUnit);
            UNITROOM_RemoveUnitFromRoom(pUnit);
            sub_000000014048FAA0_RemoveAndFreeUnit(pGame, pUnit);

            const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pGame->nDataSet, UNITS_GetUnitClassId(pTarget, "D2Game\\src\\Ai\\AiThink4.cpp", 6366));
            if (UNITS_GetUnitMode(pTarget) == 1)
            {
                EVENT_SetEvent(pGame, pTarget, 1, pGame->dwGameFrame + 1 + (pObjectsTxtRecord->dwFrameCnt1 >> 8), 0, 0, 0);
            }
            return;
        }

        sub_00000001404A7270_SetVelocity(pUnit, 1, 0, 0);
        sub_00000001404A86D0(pGame, pUnit, pTarget);
        return;
    }

    AITACTICS_Idle(pGame, pUnit, 25);
}
