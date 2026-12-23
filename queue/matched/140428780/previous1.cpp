// Unless quest record 5 has state 0 set with states 13 and 14 clear, call 0x140367660 for quest 5 on the player.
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
void sub_0000000140367660(D2GameStrc* pGame, D2UnitStrc* pPlayer, uint8_t nQuest);   // 0x0000000140367660

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

// 0x0000000140428780
int sub_0000000140428780(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame, (Unit_14030DF30*)pPlayer);
    D2_ASSERT(pQuestFlags);

    if (!QUESTRECORD_GetQuestState(pQuestFlags, 5, 0) || QUESTRECORD_GetQuestState(pQuestFlags, 5, 13) || QUESTRECORD_GetQuestState(pQuestFlags, 5, 14))
        sub_0000000140367660(pGame, pPlayer, 5);

    return 0;
}
