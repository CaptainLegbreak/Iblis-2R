// Quest NPC check: true for the message 0x203 while the quest is in state 1 (+0x14) and the player's record does
// not have bit 0 of the quest it watches (+0x2F0).

struct D2BitBufferStrc;

struct D2QuestDataStrc
{
    char _unk0x000[0x14];
    unsigned char fState;                            // +0x14
    char _unk0x015[0x2DB];
    int nQuestFilter;                                // +0x2F0
};

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x0000000140546930
bool sub_0000000140546930(D2QuestDataStrc* pQuestData, short nMessage, void* pUnused, D2BitBufferStrc* hQuestRecord)
{
    if (nMessage == 0x203 && pQuestData->fState == 1 && !QUESTRECORD_GetQuestState(hQuestRecord, pQuestData->nQuestFilter, 0))
    {
        return true;
    }

    return false;
}
