// a2q4.cpp: true when quest 13's data exists, its flag at +0x11 is set and its flag at +0x2B is clear. Written from
// the disassembly.

struct D2GameStrc;

struct D2QuestDataStrc
{
    char _unk0x00[0x11];
    bool bNotIntro;                                  // +0x11
    char _unk0x12[0x19];
    bool bFlag2B;                                    // +0x2B
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x000000014059EC70
int sub_000000014059EC70(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 13);
    if (pQuest && pQuest->bNotIntro && !pQuest->bFlag2B)
        return 1;
    return 0;
}
