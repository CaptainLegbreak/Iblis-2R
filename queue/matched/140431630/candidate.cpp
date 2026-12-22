// Quest callback for NPC 367: unless state 0 of quest record 24 is set, start that NPC's scroll text chain
// (QUESTS_InitScrollTextChain in D2MOO's naming) at index 0. The bit helper and the class-id helper are inlined
// across files (LTCG).
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2GameStrc;
struct D2QuestDataStrc;
struct D2TextHeaderStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    D2TextHeaderStrc* pTextControl;         // 0x28
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void QUESTS_InitScrollTextChain(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

// 0x0000000140431630
void sub_0000000140431630(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    if (!pQuestArg->pTarget || pQuestArg->pTarget->dwClassId != 367)
        return;

    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pQuestArg->pGame, (Unit_14030DF30*)pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);

    if (QUESTRECORD_GetQuestState(pQuestFlags, 24, 0))
        return;

    QUESTS_InitScrollTextChain(pQuestData, pQuestArg->pTextControl, UNITS_GetClassId(pQuestArg->pTarget), 0);
}
