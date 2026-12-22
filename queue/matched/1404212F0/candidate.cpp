#include "D2Assert.h"
struct D2GameStrc;
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x13 - 0x12];
    unsigned char nState;                   // 0x13
    unsigned char nInitNo;                  // 0x14
    char unk0x15[0x1C - 0x15];
    unsigned char nStatusFlags;             // 0x1C
    char unk0x1D[0x288 - 0x1D];
    void* p288;                             // 0x288
    char unk0x290[0x2F0 - 0x290];
    int nQuest;                             // 0x2F0
};
struct D2BitBufferStrc { unsigned char* pBuffer; };
const int g_dwBitMasks[32] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824, (-2147483647-1) }; // 0x000000014165ABB0
// Inlined QuestRecord.cpp bit-state accessor.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pFlags, int nQuest, int nState)
{
    D2_ASSERT(pFlags);
    __int64 nBit = nQuest * 16;
    nBit += nState;
    return (g_dwBitMasks[nBit & 7] & pFlags->pBuffer[nBit >> 3]) != 0;
}
// 0x00000001404212F0
bool sub_00000001404212F0(D2QuestDataStrc* pQuest, short nClass, void* pUnused, D2BitBufferStrc* pFlags)
{
    if (nClass != 148) return false;
    if (QUESTRECORD_GetQuestState(pFlags, pQuest->nQuest, 0)) return false;
    if (pQuest->bNotIntro == 1 && pQuest->nInitNo == 1 && !QUESTRECORD_GetQuestState(pFlags, pQuest->nQuest, 1)) return true;
    if (QUESTRECORD_GetQuestState(pFlags, pQuest->nQuest, 1)) return true;
    return false;
}
