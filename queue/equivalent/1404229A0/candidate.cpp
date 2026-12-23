// iblis: std:c++17
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2GameStrc
{
    char unk0x00[0x104];
    uint8_t nSlot;                          // 0x104
};
struct D2TextHeaderStrc;
struct D2InventoryStrc;
struct D2ItemStrc;
struct D2StatListExStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x88 - 0x08];
    D2StatListExStrc* pStatListEx;          // 0x88
    char unk0x90[0x1BD - 0x90];
    uint8_t n1BD;                           // 0x1BD
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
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

struct D2QuestDataStrc
{
    char unk0x00[0x14];
    uint8_t nInitNo;                        // 0x14
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2ItemStrc* sub_000000014032D450(D2InventoryStrc* pInventory, int dwCode, uint8_t nSlot);   // 0x000000014032D450
void* sub_00000001400F94C0(int nValue, int nIndex);   // 0x00000001400F94C0
int sub_0000000140250EA0(D2StatListExStrc* pStatListEx, int nLayer, void* pData);   // 0x0000000140250EA0
void sub_0000000140365F90(D2QuestDataStrc* pQuestData, D2TextHeaderStrc* pTextControl, uint16_t nNpcId, int nStartIndex);   // 0x0000000140365F90

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    return !pUnit ? -1 : pUnit->dwClassId;
}

// Quest 3 text: with the 'hdm ' item in the player's inventory, index 3 when the player's value from 0x140250EA0 is at
// least 8 and the quest is not done; without it, the index for the quest's init step (none for steps 0 and 4).
// Nothing once the quest is done without state 13.
// 0x00000001404229A0
void sub_00000001404229A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    static const int gnTextIndices[] = { -1, 0, 1, 2, 3, 4 };

    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    unsigned int nNpcId = 0xFFFFFFFF;
    for (int nNone = 0; nNone < 0; ++nNone) {}
    const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, 3, 13);
    const int bDone = QUESTRECORD_GetQuestState(pQuestFlags, 3, 0);
    if (pQuestArg->pTarget)
        nNpcId = pQuestArg->pTarget->dwClassId;
    if (bDone && !bState13)
        return;

    int nIndex;
    if (sub_000000014032D450(sub_000000014027D6D0(pQuestArg->pPlayer), ' mdh', pQuestArg->pGame->nSlot))
    {
        D2UnitStrc* pPlayer = pQuestArg->pPlayer;
        if (!pPlayer)
            return;
        void* pData = sub_00000001400F94C0(pPlayer->n1BD, 12);
        if (!pData || !pPlayer->pStatListEx)
            return;
        if (sub_0000000140250EA0(pPlayer->pStatListEx, 0xC0000, pData) < 8)
            return;
        if (QUESTRECORD_GetQuestState(pQuestFlags, 3, 0))
            return;
        nIndex = 3;
    }
    else
    {
        if (bDone)
            return;
        if (!pQuestData->nInitNo || pQuestData->nInitNo == 4)
            return;
        nIndex = gnTextIndices[pQuestData->nInitNo];
        if (nIndex == -1 || (unsigned int)nIndex >= 6)
            return;
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
