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
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSound, D2UnitStrc* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// Returns true when state 8 of quest record 37 is set and state 7 is not; otherwise plays sound 0x14 on the player.
// 0x0000000140379E80
bool sub_0000000140379E80(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 37, 8) && !QUESTRECORD_GetQuestState(pQuestFlags, 37, 7))
        return true;

    SUNIT_AttachSound(pPlayer, 0x14, pPlayer);
    return false;
}
