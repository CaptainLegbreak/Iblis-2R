struct D2UnitStrc;
struct D2GameStrc
{
    char pad000[0x170];
    int nFrame;                             // 0x170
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
    unsigned char nDifficulty;              // 0x38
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
void D2GAME_ModeChange(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x000000014038C4A0
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x00000001403D47E0
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x00000001403D4660
inline void AITACTICS_ChangeModeAndTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, D2UnitStrc* pTargetUnit)
{
    ModeChange tModeChange;
    sub_000000014038CB80(pUnit, nMode, (SlotState_14038CB80*)&tModeChange);
    tModeChange.target = pTargetUnit;
    D2GAME_ModeChange(pGame, &tModeChange, 1);
}

// Uses its skill a number of times, waits, then attacks as many times as it may, and starts over.
// 0x000000014045FD60
void sub_000000014045FD60(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pTick)
{
    D2AiControlStrc* pControl = pTick->pAiControl;
    D2UnitStrc* pTarget = pTick->pTarget;
    D2MonStatsTxt* pRecord = pTick->pMonstatsTxt;
    const unsigned char nDifficulty = pTick->nDifficulty;
    if (!pControl->dwAiParam[1])
        pControl->dwAiParam[1] = pRecord->wAiParam[0][nDifficulty];
    if (pGame->nFrame < pControl->dwAiParam[2])
    {
        sub_00000001403D47E0(pGame, pUnit, 10);
        return;
    }
    if (pRecord->nSkill[0] >= 0 && !pControl->dwAiParam[0])
    {
        AITACTICS_UseSkill(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), pRecord->nSkillMode[0], pRecord->nSkill[0], reinterpret_cast<Unit*>(pTarget), 0, 0, 0);
        --pControl->dwAiParam[1];
        if (pControl->dwAiParam[1] <= 0)
        {
            pControl->dwAiParam[0] = 1;
            pControl->dwAiParam[1] = pRecord->wAiParam[3][nDifficulty];
            pControl->dwAiParam[2] = pGame->nFrame + pRecord->wAiParam[2][nDifficulty];
        }
        else
            pControl->dwAiParam[2] = pGame->nFrame + pRecord->wAiParam[1][nDifficulty];
    }
    else
    {
        AITACTICS_ChangeModeAndTargetUnit(pGame, pUnit, 4, pTarget);
        --pControl->dwAiParam[1];
        if (pControl->dwAiParam[1] <= 0)
        {
            pControl->dwAiParam[0] = 0;
            pControl->dwAiParam[1] = pRecord->wAiParam[0][nDifficulty];
            pControl->dwAiParam[2] = pGame->nFrame + pRecord->wAiParam[4][nDifficulty];
        }
        else
            pControl->dwAiParam[2] = pGame->nFrame + pRecord->wAiParam[5][nDifficulty];
    }
}
