// Quest monster-death handler: when monster class 251 dies with its pending flag set, re-runs the quest-state
// update (0x1403B7DB0) on every player with the state byte at 4 and clears that flag and the timer; when class 201
// dies with either of its two pending flags set, does the same with state 1 or 6, then clears the timer and runs the
// follow-up update (0x1403B7E30) on every player.
struct D2GameStrc;
struct D2UnitStrc;

typedef int (*UnitCallback_14032D5F0)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback_14032D5F0 pfnCallback);   // 0x000000014032D5F0
int sub_00000001403B7DB0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403B7DB0
int sub_00000001403B7E30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403B7E30

struct Monster_1403B7F40
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};

struct D2QuestArgStrc_1403B7F40
{
    D2GameStrc* pGame;                      // 0x00
    int nEvent;                             // 0x08
    char _unk0x0C[4];
    Monster_1403B7F40* pTarget;             // 0x10
};

struct D2QuestDataStrc_1403B7F40
{
    int nQuest;                             // 0x00
    char _unk0x04[4];
    D2GameStrc* pGame;                      // 0x08
    char _unk0x10[3];
    unsigned char nState;                   // 0x13
    char _unk0x14[8];
    unsigned char b1C;                      // 0x1C
    char _unk0x1D[0x0B];
    unsigned char bPending201a;             // 0x28
    unsigned char bPending251;              // 0x29
    unsigned char bPending201b;             // 0x2A
    char _unk0x2B[6];
    unsigned char b31;                      // 0x31
    char _unk0x32[0x280 - 0x32];
    unsigned long long nTimer;              // 0x280
};

// 0x00000001403B7F40
void sub_00000001403B7F40(D2QuestDataStrc_1403B7F40* pQuest, D2QuestArgStrc_1403B7F40* pArg)
{
    int nClass = !pArg->pTarget ? -1 : pArg->pTarget->dwClassId;
    if ((short)nClass == 251)
    {
        if (pQuest->bPending251 == 1)
        {
            pQuest->b1C = 0;
            pQuest->nState = 4;
            SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, (UnitCallback_14032D5F0)sub_00000001403B7DB0);
            pQuest->bPending251 = 0;
            pQuest->nTimer = 0;
            pQuest->b31 = 0;
        }
    }
    else if ((short)nClass == 201)
    {
        if (pQuest->bPending201a == 1)
        {
            pQuest->b1C = 0;
            pQuest->nState = 1;
            SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, (UnitCallback_14032D5F0)sub_00000001403B7DB0);
            pQuest->bPending201a = 0;
        }
        else if (pQuest->bPending201b == 1)
        {
            pQuest->b1C = 0;
            pQuest->nState = 6;
            SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, (UnitCallback_14032D5F0)sub_00000001403B7DB0);
            pQuest->bPending201b = 0;
        }
        else
            return;
        pQuest->nTimer = 0;
        SUNIT_IterateUnitsOfType(pQuest->pGame, 0, nullptr, (UnitCallback_14032D5F0)sub_00000001403B7E30);
    }
}
