// Quest NPC filter: true for NPC 155 while quest record bit (0, 0) is not set. Written from the disassembly.

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2BitBufferStrc;

int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50

// 0x00000001405DCDD0
bool sub_00000001405DCDD0(D2QuestDataStrc* pQuestData, unsigned short nNpcId, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags)
{
    if (nNpcId == 155 && !QUESTRECORD_GetQuestState(pQuestFlags, 0, 0))
    {
        return true;
    }

    return false;
}
