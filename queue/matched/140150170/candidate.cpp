#include "D2Assert.h"

// Whether the quest shown in UI slot nSlot is open to start: the slot is in use, the quest's record exists, the
// quest-state bits 13, 1, 0 and 14 are all clear, and for slot 1 the quest's detail record is below level 5.
const int g_dwBitMasks[32] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824, (-2147483647-1) }; // 0x0000000141578EC0

struct BitBuffer_140C3D4F0
{
    unsigned char* pBits;                   // 0x00
};

struct Buffer_140149A20;
extern Buffer_140149A20* g_0000000141DEBD10;   // 0x0000000141DEBD10
struct D2QuestRecordStrc;
extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08

struct Quest_140C3CE90
{
    char unk0x00[0x10];
    int nLevel;                             // 0x10
    int nId;                                // 0x14
};
extern const Quest_140C3CE90 g_000000014156BFC0[0x29];   // 0x000000014156BFC0

struct QuestDetail_14014F790
{
    char unk0x000[0x133];
    unsigned char nState;                   // 0x133
    char unk0x134[0x140 - 0x134];
};
void sub_000000014014F790(int nQuestId, QuestDetail_14014F790* pDetail);   // 0x000000014014F790

extern int g_0000000141DEBF78;   // 0x0000000141DEBF78
extern unsigned char g_0000000141DEBF50[0x25];   // 0x0000000141DEBF50

inline int FindQuest_140150170(int nLevel)
{
    for (int i = 0; i < 0x29; ++i)
    {
        if (g_000000014156BFC0[i].nLevel == nLevel)
            return i;
    }
    return -1;
}

inline bool GetQuestBit_140150170(const BitBuffer_140C3D4F0* pBuffer, int nQuestId, int nBit)
{
    // non-original: an empty loop, no code is left of it, so that the compiler keeps the order of the original here
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    const long long nIndex = (long long)(nQuestId << 4) + nBit;
    // non-original: an empty loop, no code is left of it, so that the compiler keeps the order of the original here
    for (int nOnce = 1; nOnce < 2; ++nOnce) {}
    return (pBuffer->pBits[nIndex >> 3] & g_dwBitMasks[nIndex & 7]) != 0;
}

// 0x0000000140150170
bool sub_0000000140150170(int nSlot)
{
    D2_ASSERT(g_0000000141DEBF78);
    D2_ASSERT(nSlot < 0x25);

    if (!g_0000000141DEBF50[nSlot])
        return false;

    const int nIndex = FindQuest_140150170(nSlot);
    const Quest_140C3CE90* pQuest = nIndex != -1 ? &g_000000014156BFC0[nIndex] : nullptr;
    if (!pQuest)
        return false;

    const BitBuffer_140C3D4F0* pFlags = reinterpret_cast<const BitBuffer_140C3D4F0*>(g_0000000141DEBD10);
    const int nQuestId = pQuest->nId;
    if (!pFlags || GetQuestBit_140150170(pFlags, nQuestId, 13))
        return false;

    const BitBuffer_140C3D4F0* pState = reinterpret_cast<const BitBuffer_140C3D4F0*>(g_0000000141DEBD08);
    if (!pState)
        return false;
    if (GetQuestBit_140150170(pState, nQuestId, 1) || GetQuestBit_140150170(pState, nQuestId, 0) || GetQuestBit_140150170(pState, nQuestId, 14))
        return false;

    if (nSlot == 1)
    {
        QuestDetail_14014F790 tDetail;
        sub_000000014014F790(nQuestId, &tDetail);
        if (tDetail.nState >= 5)
            return false;
    }
    return true;
}


