struct D2GameStrc;
struct D2UnitStrc;
struct D2QuestDataStrc
{
    unsigned char pad0000[0x11];
    unsigned char bNotIntro;
    unsigned char pad0012;
    unsigned char fLastState;
    unsigned char pad0014[8];
    unsigned char nStatusFlags;
    unsigned char pad001D[0x89];
    unsigned char bWorldStoneChamberOpen;
};
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc*, int); // 0x0000000140518220
int sub_00000001405509C0(D2GameStrc*, D2UnitStrc*, void*); // 0x00000001405509C0
using QUESTUNITITERATE = int(*)(D2GameStrc*, D2UnitStrc*, void*);
void QUESTS_UnitIterate(D2QuestDataStrc*, int, D2UnitStrc*, QUESTUNITITERATE, bool); // 0x0000000140517B40
// 0x0000000140546DD0
void ACT5Q5_OpenWorldStoneChamber(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 36);
    if (pQuest)
    {
        pQuest->bWorldStoneChamberOpen = 1;
        if (pQuest->bNotIntro && pQuest->fLastState < 3)
        {
            pQuest->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuest, 3, nullptr, sub_00000001405509C0, true);
        }
    }
}
