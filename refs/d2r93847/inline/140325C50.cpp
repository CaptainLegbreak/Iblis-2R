// 0x0000000140325C50  D2Common\src\QuestRecord\QuestRecord.cpp
// From Iblis-Codex's QUESTRECORD_GetQuestState (1.14d 0x0065C310), adapted for x64; name from D2MOO (MIT).
#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                     // +0x00
};

int sub_0000000140A1BA50_GetBit(unsigned char* pBuffer, int nBit);   // 0x0000000140A1BA50

// 0x0000000140325C50
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState)
{
#line 33 "D2Common\\src\\QuestRecord\\QuestRecord.cpp"
    D2_ASSERT(hQuestRecord);

    return sub_0000000140A1BA50_GetBit(hQuestRecord->pBuffer, nState + 16 * nQuest) != 0;
}
