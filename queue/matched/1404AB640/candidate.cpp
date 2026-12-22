struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                         // 0x170
};
struct D2UnitStrc;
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
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc* pUnit, int nSlot, SlotState_1403E5120* pState);   // 0x00000001403E5120
void sub_00000001403E4A40(D2GameStrc* pGame, ModeChange* pChange, int nFlag);   // 0x00000001403E4A40
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay);   // 0x000000014042C5B0
struct Game;
struct Unit;
int UseSkill(Game* pGame, Unit* pUnit, unsigned char nMode, int nSkill, Unit* pTarget, int nX, int nY, unsigned char bFlag);   // 0x000000014042C430

struct D2MonStatsTxt_1404AB640
{
    char unk0x00[0x90];
    short wAiParam[6][3];                   // 0x90
    char unk0xB4[0x1C4 - 0xB4];
    short nSkill;                           // 0x1C4
    char unk0x1C6[0x1D4 - 0x1C6];
    unsigned char nSkillMode;               // 0x1D4
};
struct D2AiControlStrc_1404AB640
{
    char unk0x00[0x44];
    int nState;                             // 0x44
    int nCount;                             // 0x48
    int nNextFrame;                         // 0x4C
};
struct D2AiTickParamStrc
{
    D2AiControlStrc_1404AB640* pAiControl;  // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    char unk0x18[0x28 - 0x18];
    D2MonStatsTxt_1404AB640* pMonstatsTxt;  // 0x28
    char unk0x30[0x3C - 0x30];
    unsigned char nDifficulty;              // 0x3C
};

// AI think: alternates between casting its monstats skill and attacking, each for a counted number of turns, waiting
// the matching AI parameter between turns; waits 10 frames until its next turn is due.
// 0x00000001404AB640
void sub_00000001404AB640(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    D2AiControlStrc_1404AB640* pAiControl = pAiTickParam->pAiControl;
    D2UnitStrc* pTarget = pAiTickParam->pTarget;
    D2MonStatsTxt_1404AB640* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    unsigned long long nDifficulty = pAiTickParam->nDifficulty;
    if (!pAiControl->nCount)
        pAiControl->nCount = pMonStatsTxt->wAiParam[0][nDifficulty];
    if (pGame->frame < pAiControl->nNextFrame)
    {
        sub_000000014042C5B0(pGame, pUnit, 10);
        return;
    }
    if (pMonStatsTxt->nSkill >= 0 && !pAiControl->nState)
    {
        UseSkill((Game*)pGame, (Unit*)pUnit, pMonStatsTxt->nSkillMode, pMonStatsTxt->nSkill, (Unit*)pTarget, 0, 0, 0);
        --pAiControl->nCount;
        if (pAiControl->nCount <= 0)
        {
            pAiControl->nState = 1;
            pAiControl->nCount = pMonStatsTxt->wAiParam[3][nDifficulty];
            pAiControl->nNextFrame = pGame->frame + pMonStatsTxt->wAiParam[2][nDifficulty];
        }
        else
            pAiControl->nNextFrame = pGame->frame + pMonStatsTxt->wAiParam[1][nDifficulty];
    }
    else
    {
        ModeChange tModeChange;
        sub_00000001403E5120(pUnit, 4, (SlotState_1403E5120*)&tModeChange);
        tModeChange.target = pTarget;
        sub_00000001403E4A40(pGame, &tModeChange, 1);
        --pAiControl->nCount;
        if (pAiControl->nCount <= 0)
        {
            pAiControl->nState = 0;
            pAiControl->nCount = pMonStatsTxt->wAiParam[0][nDifficulty];
            pAiControl->nNextFrame = pGame->frame + pMonStatsTxt->wAiParam[4][nDifficulty];
        }
        else
            pAiControl->nNextFrame = pGame->frame + pMonStatsTxt->wAiParam[5][nDifficulty];
    }
}
