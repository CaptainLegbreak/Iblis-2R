#include "D2Assert.h"

// Whether the quest shown in UI slot nSlot is open to start: the slot is in use, the quest's record exists, the
// quest-state bits 13, 1, 0 and 14 are all clear, and for slot 1 the quest's detail record is below level 5.
const int g_dwBitMasks[32] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824, (-2147483647-1) }; // 0x000000014165ABB0

struct BitBuffer_140CB8730
{
    unsigned char* pBits;                   // 0x00
};

BitBuffer_140CB8730* sub_0000000140180360();   // 0x0000000140180360
void* sub_0000000140180070();   // 0x0000000140180070

struct Quest_140CB8070
{
    char unk0x00[0x10];
    int nLevel;                             // 0x10
    int nId;                                // 0x14
};
extern const Quest_140CB8070 g_0000000141621E30[0x29];   // 0x0000000141621E30

struct QuestDetail_1401840F0
{
    char unk0x000[0x133];
    unsigned char nState;                   // 0x133
    char unk0x134[0x140 - 0x134];
};
void sub_00000001401840F0(int nQuestId, QuestDetail_1401840F0* pDetail);   // 0x00000001401840F0

extern int g_0000000141EDB1E0;   // 0x0000000141EDB1E0
extern unsigned char g_0000000141EDB0F8[0x25];   // 0x0000000141EDB0F8

inline int FindQuest_140184B00(int nLevel)
{
    for (int i = 0; i < 0x29; ++i)
    {
        if (g_0000000141621E30[i].nLevel == nLevel)
            return i;
    }
    return -1;
}

inline bool GetQuestBit_140184B00(const BitBuffer_140CB8730* pBuffer, int nQuestId, int nBit)
{
    const long long nIndex = (long long)(nQuestId << 4) + nBit;
    return (pBuffer->pBits[nIndex >> 3] & g_dwBitMasks[nIndex & 7]) != 0;
}

// 0x0000000140184B00
bool sub_0000000140184B00(int nSlot)
{
    D2_ASSERT(g_0000000141EDB1E0);
    D2_ASSERT(nSlot < 0x25);

    if (!g_0000000141EDB0F8[nSlot])
        return false;

    const int nIndex = FindQuest_140184B00(nSlot);
    const Quest_140CB8070* pQuest = nIndex != -1 ? &g_0000000141621E30[nIndex] : nullptr;
    if (!pQuest)
        return false;

    const int nQuestId = pQuest->nId;
    const BitBuffer_140CB8730* pFlags = sub_0000000140180360();
    if (!pFlags || GetQuestBit_140184B00(pFlags, nQuestId, 13))
        return false;

    const BitBuffer_140CB8730* pState = (const BitBuffer_140CB8730*)sub_0000000140180070();
    if (!pState)
        return false;
    if (GetQuestBit_140184B00(pState, nQuestId, 1) || GetQuestBit_140184B00(pState, nQuestId, 0) || GetQuestBit_140184B00(pState, nQuestId, 14))
        return false;

    if (nSlot == 1)
    {
        QuestDetail_1401840F0 tDetail;
        sub_00000001401840F0(nQuestId, &tDetail);
        if (tDetail.nState >= 5)
            return false;
    }
    return true;
}
