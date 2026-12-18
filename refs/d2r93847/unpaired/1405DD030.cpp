// Quest callback: clears the status flags and cycles the status of every player in state 3.

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x1C];
    unsigned char nStatusFlags;                      // +0x1C
};

typedef int (*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
int sub_00000001405E2C00(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2C00

// 0x00000001405DD030
bool sub_00000001405DD030(void* pArgs, D2QuestDataStrc* pQuestData)
{
    pQuestData->nStatusFlags = 0;
    QUESTS_UnitIterate(pQuestData, 3, nullptr, sub_00000001405E2C00, true);
    return true;
}
