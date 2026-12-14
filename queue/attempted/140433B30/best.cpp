struct D2GameStrc;
struct D2UnitStrc;

struct UnitHead_140433B30
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};

struct Game_140433B30
{
    char unk0x000[0x106];
    unsigned char nGameType;                // 0x106
};

struct QuestData_140433B30
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x13 - 0x10];
    unsigned char nState;                   // 0x13
    char unk0x14[0x1C - 0x14];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x20 - 0x1D];
    unsigned char bPending;                 // 0x20
    char unk0x21[0x74 - 0x21];
    unsigned char b74;                      // 0x74
    unsigned char b75;                      // 0x75
};

struct QuestArg_140433B30
{
    char unk0x00[0x10];
    UnitHead_140433B30* pTarget;            // 0x10
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
int sub_00000001404339A0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001404339A0
// iblis: differs declared with the unused third callback argument so it fits the unit iterator's callback type
void sub_0000000140432AB0(QuestData_140433B30* pQuestData, unsigned char* pPending, QuestArg_140433B30* pQuestArg);   // 0x0000000140432AB0

// When the target is class 367: runs the pending update on every player first if one is pending, then, unless the
// game type at 0x106 is 1, hands the event to sub_0000000140432AB0 while flag 0x74 is set and flag 0x75 is clear.
// 0x0000000140433B30
void sub_0000000140433B30(QuestData_140433B30* pQuestData, QuestArg_140433B30* pQuestArg)
{
    UnitHead_140433B30* pTarget = pQuestArg->pTarget;
    int nClassId = pTarget ? pTarget->dwClassId : -1;
    if ((unsigned short)nClassId != 367)
        return;

    if (pQuestData->bPending == 1)
    {
        pQuestData->nStatusFlags = 0;
        pQuestData->nState = 1;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001404339A0);
        pQuestData->bPending = 0;
    }

    if (((Game_140433B30*)pQuestData->pGame)->nGameType != 1 && pQuestData->b74 && !pQuestData->b75)
        sub_0000000140432AB0(pQuestData, &pQuestData->bPending, pQuestArg);
}
