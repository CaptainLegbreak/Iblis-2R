#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct D2GameStrc
{
    char unk0x00[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
};
struct D2UnitStrc
{
    int nUnitType;                          // 0x00
    uint32_t dwClassId;                     // 0x04
};
struct D2ItemsTxt
{
    char unk0x00[0x80];
    uint32_t dwCode;                        // 0x80
};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct Level
{
    char unk0x00[0x1F8];
    int id;                                // 0x1F8
};
struct RoomData
{
    char unk0x00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    RoomData* data;                         // 0x18
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    uint8_t nAct;                           // 0x10
    char unk0x11[0x13 - 0x11];
    uint8_t nState;                         // 0x13
    char unk0x14[0x1C - 0x14];
    uint8_t nStatusFlags;                   // 0x1C
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};
struct Record_140214DE0;
struct Owner_1402C4E80;
struct Unit_1402C4E80;

Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, unsigned int nItemId);   // 0x0000000140214DE0
void* sub_00000001402C4E80(Owner_1402C4E80* pGame, Unit_1402C4E80* pPlayer);   // 0x00000001402C4E80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
int sub_00000001403B18A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403B18A0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnMasks[nBit & 7]) != 0;
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->level->id;
}

// Quest item picked up: reads the item's code, clears the status flags and checks the player's act; 'tr1 ' moves to
// state 1 unless quest 10 has state 3, 'vip ' and 'box ' and 'msf ' move to state 2 with quest 10's state 3 and to
// state 6 without it, then sub_00000001403B18A0 runs for the player.
// 0x00000001403B2300
void ACT2Q2_Callback04_ItemPickedUp(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const auto* pItemsTxtRecord = reinterpret_cast<const D2ItemsTxt*>(sub_0000000140214DE0(pQuestData->pGame->nItemsTxtVersion, !pQuestArg->pTarget ? static_cast<unsigned int>(-1) : static_cast<unsigned int>(pQuestArg->pTarget->dwClassId)));
    D2BitBufferStrc* pQuestFlags = static_cast<D2BitBufferStrc*>(sub_00000001402C4E80(reinterpret_cast<Owner_1402C4E80*>(pQuestArg->pGame), reinterpret_cast<Unit_1402C4E80*>(pQuestArg->pPlayer)));
    D2_ASSERT(pQuestFlags);
    const int bState3 = QUESTRECORD_GetQuestState(pQuestFlags, 10, 3);
    pQuestData->nStatusFlags = 0;
    if (pQuestData->nAct == DATATBLS_GetActFromLevel(pQuestArg->pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pQuestArg->pPlayer))))
    {
        D2BitBufferStrc* pPlayerFlags = static_cast<D2BitBufferStrc*>(sub_00000001402C4E80(reinterpret_cast<Owner_1402C4E80*>(pQuestArg->pGame), reinterpret_cast<Unit_1402C4E80*>(pQuestArg->pPlayer)));
        D2_ASSERT(pPlayerFlags);
    }
    const uint32_t dwCode = pItemsTxtRecord->dwCode;
    if (dwCode == ' 1rt') {
        if (bState3) return;
        pQuestData->nState = 1;
        sub_00000001403B18A0(pQuestData->pGame, pQuestArg->pPlayer);
        return;
    }
    if (dwCode == ' piv') {
        if (bState3) {
            pQuestData->nState = 2;
            sub_00000001403B18A0(pQuestData->pGame,pQuestArg->pPlayer);
            return;
        }
        pQuestData->nState = 6;
        sub_00000001403B18A0(pQuestData->pGame,pQuestArg->pPlayer);
        return;
    }
    if (dwCode == ' xob') {
        if (!bState3) {
            pQuestData->nState = 6;
            sub_00000001403B18A0(pQuestData->pGame,pQuestArg->pPlayer);
            return;
        }
        pQuestData->nState = 2;
        sub_00000001403B18A0(pQuestData->pGame,pQuestArg->pPlayer);
        return;
    }
    if (dwCode == ' fsm') {
        if (!bState3) {
            pQuestData->nState = 6;
            sub_00000001403B18A0(pQuestData->pGame,pQuestArg->pPlayer);
            return;
        }
        pQuestData->nState = 2;
        sub_00000001403B18A0(pQuestData->pGame,pQuestArg->pPlayer);
        return;
    }
}
