// D2R quest NPC filter (a3q5): true for the NPC 0xFD while the quest's reward-granted flag (quest 0x10, flag 0) is
// clear. Written from the disassembly in the shape of the Codex ActiveFilterCallbacks.

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2BitBufferStrc;

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x00000001405E9C20
bool sub_00000001405E9C20(D2QuestDataStrc* pQuest, unsigned short nNpcId, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags)
{
    if (nNpcId == 0xFD && !QUESTRECORD_GetQuestState(pQuestFlags, 0x10, 0))
    {
        return true;
    }

    return false;
}
