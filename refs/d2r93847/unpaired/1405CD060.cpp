// 0x00000001405CD060  D2Game\src\Ai\AiThink4.cpp
// D2R-only (Terror Zones): AI think 11 (init 0x1405CD2F0). Without state 56 the monster goes back to its default
// think and polls next frame. Out of range (the AI data's +0x44, else 30) it idles; otherwise it charges once
// (the AI data's +0x4C flag) with a velocity bonus from the record's +0x6A/+0x68 ratio over 100%, capped at 120,
// then keeps using its skill or attack on the target, or walks close.

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2AiThink11DataStrc
{
    char _unk0x00[0x44];
    int nMaxDistance;                                // +0x44
    char _unk0x48[0x4];
    int bCharged;                                    // +0x4C
};

struct D2AiThink11RecordStrc
{
    char _unk0x00[0x68];
    short nBase;                                     // +0x68
    short nCurrent;                                  // +0x6A
};

struct D2AiTickParamStrc
{
    D2AiThink11DataStrc* pAiData;                    // +0x00
    char _unk0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    char _unk0x18[0x8];
    int nTargetDistance;                             // +0x20
    int bCombat;                                     // +0x24
    D2AiThink11RecordStrc* pRecord;                  // +0x28
};

int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, int nSkill); // 0x000000014048B890
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk); // 0x000000014048B720
void sub_00000001404A2690(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiThink11DataStrc* pAiData, int nUnused);   // 0x00000001404A2690
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
void sub_00000001405449A0(D2UnitStrc*); // 0x00000001405449A0
void sub_00000001404A7270_SetVelocity(D2UnitStrc* pUnit, int nPathType, int nVelocityBonus, unsigned char nDistance); // 0x00000001404A7270
int sub_00000001401A2D30(unsigned char nDataSet, int nClassId, int nIndex);   // 0x00000001401A2D30
int sub_000000014010AD70(unsigned char nDataSet, int nClassId, int nIndex);   // 0x000000014010AD70
int sub_00000001404A7320(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, unsigned char, int);   // 0x00000001404A7320
int sub_00000001404A7DF0(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, unsigned char, int); // 0x00000001404A7DF0
int sub_00000001404A78E0(D2GameStrc*, D2UnitStrc*, int, D2UnitStrc*); // 0x00000001404A78E0
void sub_00000001404A8320(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char nSteps);   // 0x00000001404A8320

// 0x00000001405CD060
void sub_00000001405CD060(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    const int nDistance = pAiTickParam->nTargetDistance;
    const int bCombat = pAiTickParam->bCombat;
    D2AiThink11DataStrc* pAiData = pAiTickParam->pAiData;

    if (!STATES_CheckState(pUnit, 56))
    {
        sub_00000001404A2690(pGame, pUnit, pAiTickParam->pAiData, 0);
        EVENT_DeleteEvent(pGame, pUnit, 2, 0);
        EVENT_SetEvent(pGame, pUnit, 2, pGame->dwGameFrame + 1, 0, 0, 0);
        return;
    }

    int nMaxDistance = pAiData->nMaxDistance;
    if (!nMaxDistance)
    {
        nMaxDistance = 30;
    }
    if (nDistance > nMaxDistance)
    {
        AITACTICS_Idle(pGame, pUnit, 10);
        return;
    }

    const D2AiThink11RecordStrc* pRecord = pAiTickParam->pRecord;
    int nPercent = 0;
    if (pRecord->nBase > 0)
    {
        nPercent = 100 * pRecord->nCurrent / pRecord->nBase;
    }

    int nVelocityBonus = nPercent < 100 ? 0 : nPercent - 100;
    if (nVelocityBonus > 120)
    {
        nVelocityBonus = 120;
    }

    if (!pAiData->bCharged)
    {
        pAiData->bCharged = 1;
        sub_00000001405449A0(pUnit);
        EVENT_DeleteEvent(pGame, pUnit, 2, 0);
        sub_00000001404A7270_SetVelocity(pUnit, 2, nVelocityBonus, 0);
#line 324 "D2Game\\src\\Ai\\AiThink4.cpp"
        const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
        if (sub_00000001401A2D30(pGame->nDataSet, nClassId, 15))
        {
            sub_00000001404A7320(pGame, pUnit, pTarget, 30, 0);
        }
        else
        {
            sub_00000001404A7DF0(pGame, pUnit, pTarget, 30, 0);
        }
        return;
    }

    if (bCombat)
    {
#line 338 "D2Game\\src\\Ai\\AiThink4.cpp"
        const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
        if (!sub_000000014010AD70(pGame->nDataSet, nClassId, 9))
        {
#line 338 "D2Game\\src\\Ai\\AiThink4.cpp"
            const int nClassId2 = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
            if (sub_00000001401A2D30(pGame->nDataSet, nClassId2, 4))
            {
                sub_00000001404A78E0(pGame, pUnit, 4, pTarget);
                return;
            }
        }
    }

    sub_00000001404A7270_SetVelocity(pUnit, 2, nVelocityBonus, 0);
    int bResult;
#line 347 "D2Game\\src\\Ai\\AiThink4.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    if (sub_00000001401A2D30(pGame->nDataSet, nClassId, 15))
    {
        bResult = sub_00000001404A7320(pGame, pUnit, pTarget, 30, 1);
    }
    else
    {
        bResult = sub_00000001404A7DF0(pGame, pUnit, pTarget, 30, 1);
    }

    if (!bResult)
    {
        sub_00000001404A8320(pGame, pUnit, 6);
    }
}
