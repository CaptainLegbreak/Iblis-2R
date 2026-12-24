#include "D2Assert.h"
struct D2QuestDataStrc { char unknown[0x14]; unsigned char fState; char gap[0x2F0-0x15]; int eFilter; };
struct D2BitBufferStrc { unsigned char* pBuffer; };
const int g_dwBitMasks[32] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824, (-2147483647-1) }; // 0x0000000141578EC0
// Inlined QuestRecord.cpp bit-state accessor.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pFlags, int nQuest, int nState)
{
    D2_ASSERT(pFlags);
    __int64 nBit = nQuest * 16;
    nBit += nState;
    return (g_dwBitMasks[nBit & 7] & pFlags->pBuffer[nBit >> 3]) != 0;
}
// 0x00000001403C9D90
bool sub_00000001403C9D90(D2QuestDataStrc* pQuest, short nClass, void* pUnused, D2BitBufferStrc* pFlags)
{
    if (nClass != 150) return false;
    if (QUESTRECORD_GetQuestState(pFlags, pQuest->eFilter, 0)) return false;
    if (pQuest->fState == 1 && !QUESTRECORD_GetQuestState(pFlags, pQuest->eFilter, 1)) return true;
    if (QUESTRECORD_GetQuestState(pFlags, pQuest->eFilter, 1)) return true;
    return false;
}
