// a3q6.cpp: when quest 19's flag at +0x2C is set, puts the context's unit into mode 2.

struct D2GameStrc;
struct D2UnitStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x2C];
    unsigned char n2C;                                     // +0x2C
};

struct sub_00000001405EBBE0_Context
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* pUnit;                               // +0x08
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0

// 0x00000001405EBBE0
void sub_00000001405EBBE0(sub_00000001405EBBE0_Context* pContext)
{
    if (QUESTS_GetQuestData(pContext->pGame, 19)->n2C)
    {
        UNITS_ChangeAnimMode(pContext->pUnit, 2);
    }
}
