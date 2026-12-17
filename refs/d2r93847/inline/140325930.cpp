// 0x0000000140325930  D2Common\src\QuestRecord\QuestRecord.cpp
// Converted by tools/codex_convert.py from Iblis-Codex's QUESTRECORD_ResetIntermediateStateFlags (1.14d 0x0065C3E0, Source/D2Common/QuestRecord/QuestRecord.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2BitBufferStrc;

struct D2BitBufferStrc
{
    unsigned char* pBuffer;
    int nBits;
    int nPos;
    int nPosBits;
    int bFull;
};


void sub_0000000140A1B810(unsigned char* pBits, int nBit);   // 0x0000000140A1B810


// 0x0000000140325930
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest)
{
#line 63 "D2Common\\src\\QuestRecord\\QuestRecord.cpp"
    D2_ASSERT(hQuestRecord);

    for (int i = 2; i <= 11; ++i)
    {
        sub_0000000140A1B810(hQuestRecord->pBuffer, 16 * nQuest + i);
    }
}
