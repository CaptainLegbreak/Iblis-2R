#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
    char unk0x08[0xB2 - 0x08];
    uint16_t nSoundId;                      // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                 // 0xB8
    char unk0xC0[0x124 - 0xC0];
    uint32_t dwFlagEx;                      // 0x124
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// QUESTRECORD_GetQuestState and SUNIT_AttachSound, inlined across files by LTCG.
inline int QuestRecord_GetBit(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] >> (nBit & 7)) & 1;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSound, D2UnitStrc* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// If states 1 and 13 of quest record 6 is set, play sound 0x28 on the player.
// 0x00000001403D2AE0
int sub_00000001403D2AE0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QuestRecord_GetBit(pQuestFlags, 6, 1) && QuestRecord_GetBit(pQuestFlags, 6, 13))
        SUNIT_AttachSound(pPlayer, 0x28, pPlayer);
    return 0;
}
