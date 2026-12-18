// Source/D2Game/Quests/a4q2.cpp
// Sets the quest state to 1 when it is still 0 and the quest has started. Written from the disassembly.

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

void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0

// 0x00000001405E6000
bool sub_00000001405E6000(D2QuestDataStrc* pQuestData)
{
    if (!pQuestData->fState && pQuestData->bNotIntro == 1)
    {
#line 116 "D2Game\\src\\Quests\\a4q2.cpp"
        QUESTS_StateDebug(pQuestData, 1, __FILE__, __LINE__);
    }

    return true;
}
