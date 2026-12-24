// Unless quest record 5 has state 0 set with states 13 and 14 clear, call 0x14031C300 for quest 5 on the player.
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80* pOwner, Unit_1402C4E80* pUnit);   // 0x00000001402C4E80
void sub_000000014031C300(D2GameStrc* pGame, D2UnitStrc* pPlayer, char nValue);   // 0x000000014031C300

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x00000001403D0700
int sub_00000001403D0700(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame, (Unit_1402C4E80*)pPlayer);
    D2_ASSERT(pQuestFlags);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 5, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 5, 13) || QUESTRECORD_GetQuestState(pQuestFlags, 5, 14))
        sub_000000014031C300(pGame, pPlayer, 5);

    return 0;
}
