// D2R quest NPC filter (unknown): true for the NPC 0x16F while the quest's reward-granted flag (quest 0x18, flag 0) is
// clear. Written from the disassembly in the shape of the Codex ActiveFilterCallbacks.

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2BitBufferStrc;

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x00000001405E47C0
bool sub_00000001405E47C0(D2QuestDataStrc* pQuest, unsigned short nNpcId, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags)
{
    if (nNpcId == 0x16F && !QUESTRECORD_GetQuestState(pQuestFlags, 0x18, 0))
    {
        return true;
    }

    return false;
}
