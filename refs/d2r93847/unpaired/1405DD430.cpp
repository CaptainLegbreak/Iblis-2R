// Source/D2Game/Quests/a1q4.cpp
// From Iblis-Codex's ACT1Q4_Timer_RemoveCainFromTristram (1.14d).

struct D2GameStrc;
struct D2UnitStrc;

typedef int (*SUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

struct D2Act1Quest4Strc
{
    char _unk0x00[0x46];
    unsigned char bTimerActive;                      // +0x46
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x10];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT1Q4_UnitIterate_RemoveCainFromTristram(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405DF8E0

// 0x00000001405DD430
bool ACT1Q4_Timer_RemoveCainFromTristram(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 1, nullptr, ACT1Q4_UnitIterate_RemoveCainFromTristram);
    pQuestData->tQuestDataEx.bTimerActive = 0;
    return true;
}
