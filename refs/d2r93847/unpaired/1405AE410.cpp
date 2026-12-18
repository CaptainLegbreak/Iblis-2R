// 0x00000001405AE410  D2Game\src\Ai\AiThink2.cpp
// Adapted from Iblis-Codex AITHINK_Fn076_EvilHole (1.14d 0x005FB410). AI params are monstats' wAiParam[n][difficulty]
// read inline; each spawned minion is marked (0x14034E8D0, 0x14034F010) instead of D2's flag bits.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2AiControlStrc
{
    char _unk0x00[0x44];
    int dwAiParam[3];                                // +0x44
};

struct D2MonStatsTxt
{
    char _unk0x00[0x90];
    short wAiParam[8][3];                            // +0x90
};

struct D2AiTickParamStrc
{
    D2AiControlStrc* pAiControl;                     // +0x00
    char _unk0x08[0x18];
    int nTargetDistance;                             // +0x20
    int bCombat;                                     // +0x24
    D2MonStatsTxt* pMonstatsTxt;                     // +0x28
    char _unk0x30[0x8];
    unsigned char nDifficulty;                       // +0x38
};

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
void AITACTICS_Idle(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6D10
void sub_00000001404A7930(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x00000001404A7930
void sub_00000001404A6E50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames);   // 0x00000001404A6E50
void sub_00000001403AF580(D2UnitStrc* pUnit, int* pMonsterId, int* pX, int* pY, int* pAnimMode, int nArg, void* pArg);   // 0x00000001403AF580
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
void sub_000000014034E8D0(D2UnitStrc* pUnit, int nValue);   // 0x000000014034E8D0
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void UNITS_SetOverlay(D2UnitStrc* pUnit, int nOverlay, int nLayer);   // 0x0000000140349020

// 0x00000001405AE410
void AITHINK_Fn076_EvilHole(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    const int nDistance = pAiTickParam->nTargetDistance;
    D2MonStatsTxt* pMonStatsTxt = pAiTickParam->pMonstatsTxt;
    D2AiControlStrc* pAiControl = pAiTickParam->pAiControl;
    const unsigned char nDifficulty = pAiTickParam->nDifficulty;
    const int nMode = UNITS_GetUnitMode(pUnit);

    if (pAiControl->dwAiParam[0] <= 0)
    {
        pAiControl->dwAiParam[0] = pMonStatsTxt->wAiParam[1][nDifficulty] + pGame->dwGameFrame;
        pAiControl->dwAiParam[1] = pMonStatsTxt->wAiParam[0][nDifficulty];
    }

    if (nMode == 1)
    {
        if (nDistance > 5)
        {
            AITACTICS_Idle(pGame, pUnit, 5);
            return;
        }

        sub_00000001404A7930(pGame, pUnit, 10, 0, 0);
        sub_00000001404A6E50(pGame, pUnit, 20);
        return;
    }

    if (nMode == 10)
    {
        sub_00000001404A7930(pGame, pUnit, 11, 0, 0);
        sub_00000001404A6E50(pGame, pUnit, 20);
        return;
    }

    if (nMode == 11 && pAiControl->dwAiParam[1] > 0)
    {
        if (pGame->dwGameFrame > pAiControl->dwAiParam[0])
        {
            pAiControl->dwAiParam[0] = pMonStatsTxt->wAiParam[1][nDifficulty] + pGame->dwGameFrame;

            int nMonsterId;
            int nX;
            int nY;
            int nAnimMode;
            sub_00000001403AF580(pUnit, &nMonsterId, &nX, &nY, &nAnimMode, 0, nullptr);

            const int nSpawnY = nY;
            const int nSpawnX = nX;
            D2ActiveRoomStrc* pUnitRoom = UNITS_GetRoom(pUnit);
            D2ActiveRoomStrc* pRoom = COLLISION_GetRoomBySubTileCoordinates(pUnitRoom, nSpawnX, nSpawnY);
            if (pRoom)
            {
                D2UnitStrc* pMonster = SpawnMonster(pGame, pRoom, nX, nY, nMonsterId, nAnimMode, 2, 0x42);
                if (pMonster)
                {
                    --pAiControl->dwAiParam[1];
                    sub_000000014034E8D0(pMonster, 1);
                    sub_000000014034F010(pMonster, 1);

#line 7796 "D2Game\\src\\Ai\\AiThink2.cpp"
                    if (UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__) == 0x2C7)
                    {
                        STATES_ToggleState(pMonster, 0xB8, 1);
                        UNITS_SetOverlay(pMonster, 0xCA, 0);
                    }
                }
            }
        }

        sub_00000001404A6E50(pGame, pUnit, pMonStatsTxt->wAiParam[1][nDifficulty]);
        return;
    }

    sub_00000001404A7930(pGame, pUnit, 0, 0, 0);
}
