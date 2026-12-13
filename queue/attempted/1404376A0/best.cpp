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
    int id;                                 // 0x08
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

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    char unk0x00[0x11];
    bool bNotIntro;                         // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1E8 - 0x15];
    D2QuestGUIDStrc tPlayerGUIDs;           // 0x1E8
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2ItemStrc* sub_000000014032D450(D2InventoryStrc* pInventory, int dwCode, int nSlot);   // 0x000000014032D450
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

inline int QUESTS_CheckPlayerGUID(D2QuestGUIDStrc* pGUIDs, int nGUID)
{
    const long long nCount = pGUIDs->nGUIDCount;
    if (nCount)
    {
        long long i = 0;
        const int* pGUID = pGUIDs->dwPlayerGUIDs;
        do
        {
            if (*pGUID == nGUID)
                return 1;
            ++i;
            ++pGUID;
        } while (i < nCount);
    }
    return 0;
}

// Quest 17 text: index 3 with the 'bbb ' item in the player's inventory; once quest 17 is done, index 4 for a player in
// the quest's GUID list; otherwise the index for init steps 0 to 3 after the intro. Nothing once the quest is done
// without state 13.
// 0x00000001404376A0
void sub_00000001404376A0(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    static const int gnTextIndices[] = { -1, 0, 1, 2 };

    D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
    D2_ASSERT(pQuestFlags);
    const int bDone = QUESTRECORD_GetQuestState(pQuestFlags, 17, 0);
    const int bState13 = QUESTRECORD_GetQuestState(pQuestFlags, 17, 13);
    const int nNpcId = UNITS_GetClassId(pQuestArg->pTarget);
    if (bDone && !bState13)
        return;

    int nIndex;
    const uint8_t nSlot = pQuestArg->pGame->nSlot;
    if (sub_000000014032D450(sub_000000014027D6D0(pQuestArg->pPlayer), ' bbb', nSlot))
    {
        nIndex = 3;
    }
    else if (bDone)
    {
        if (!QUESTS_CheckPlayerGUID(&pQuestData->tPlayerGUIDs, !pQuestArg->pPlayer ? -1 : pQuestArg->pPlayer->id))
            return;
        nIndex = 4;
    }
    else
    {
        if (!pQuestData->bNotIntro || pQuestData->nInitNo >= 4)
            return;
        nIndex = gnTextIndices[pQuestData->nInitNo];
        if (nIndex == -1 || (unsigned int)nIndex >= 6)
            return;
    }
    sub_0000000140365F90(pQuestData, pQuestArg->pTextControl, nNpcId, nIndex);
}
