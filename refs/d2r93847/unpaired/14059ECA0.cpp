// Source/D2Game/Quests/a2q4.cpp
// From Iblis-Codex's ACT2Q6_IsJerhynTalkDone (1.14d; D2R keeps it in a2q4.cpp).

struct D2GameStrc;

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220

// 0x000000014059ECA0
bool ACT2Q6_IsJerhynTalkDone(D2GameStrc* pGame)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 13);
    if (pQuestData && pQuestData->bNotIntro && pQuestData->fState < 2)
    {
        return false;
    }

    return true;
}
