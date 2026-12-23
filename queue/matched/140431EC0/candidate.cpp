#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2GameStrc;
struct D2UnitStrc;

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_000000014036BB80(D2UnitStrc* pPlayer, int nQuestId);   // 0x000000014036BB80

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const uint8_t gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] |= gnMasks[nBit & 7];
}

// Quest 25: unless state 0 or state 1 is set, set state 14 and notify quest 22.
// 0x0000000140431EC0
int sub_0000000140431EC0(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = ((D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer));
    D2_ASSERT(pQuestFlags);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 25, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 25, 1))
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 25, 14);
        sub_000000014036BB80(pPlayer, 22);
    }
    return 0;
}
