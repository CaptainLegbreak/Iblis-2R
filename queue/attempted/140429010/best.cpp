// Quest 5 callback for one player: unless state 0 is already set, look at the player's level. In level 25, set
// states 13 and 0, clear state 1, play sound 0x2C and add the player's unit id to quest 5's player list (12 at most);
// anywhere else set state 14. The QUESTRECORD bit helpers, QUESTS_GetQuestData and SUNIT_AttachSound are inlined
// across files (LTCG), so they are defined inline here.
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    char unk0x0C[0xB2 - 0x0C];
    uint16_t nSoundId;                      // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    Unit* pSoundSync;                       // 0xB8
    char unk0xC0[0x124 - 0xC0];
    uint32_t dwFlagEx;                      // 0x124
};

// Unit ids of the players a quest has recorded, 12 at most.
struct QuestPlayers_140429010
{
    char unk0x00[0x34];
    int nIds[12];                           // 0x34
    uint16_t nCount;                        // 0x64
};

struct Quest
{
    int id;                                 // 0x00
    char unk0x04[0x20 - 0x04];
    QuestPlayers_140429010 tPlayers;        // 0x20
    char unk0x88[0x310 - 0x88];
    Quest* next;                            // 0x310
};
struct QuestList
{
    Quest* first;                           // 0x00
};
struct Game
{
    unsigned char reserved[0x21D8];
    QuestList* quests;                      // 0x21D8
};

struct Level
{
    unsigned char reserved[504];
    int id;                                 // 0x1F8
};
struct RoomData
{
    unsigned char reserved[144];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    unsigned char reserved[24];
    RoomData* data;                         // 0x18
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct Owner_14030DF30;
struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30* pOwner, Unit_14030DF30* pUnit);   // 0x000000014030DF30
void sub_00000001402AA2B0(Unit* pUnit);   // 0x00000001402AA2B0
D2ActiveRoomStrc* UNITS_GetRoom(Unit* pUnit); // 0x14027EBF0

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    static const uint8_t m[8] = {1,2,4,8,16,32,64,128}; pQuestFlags->pBuffer[nBit >> 3] |= m[nBit & 7];
}

inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    const int nBit = nQuest * 16 + nState;
    static const uint8_t m[8] = {1,2,4,8,16,32,64,128}; pQuestFlags->pBuffer[nBit >> 3] &= ~m[nBit & 7];
}

inline unsigned int UNITS_GetUnitId(Unit* pUnit)
{
    return pUnit ? pUnit->id : -1;
}

inline Quest* QUESTS_GetQuestData(Game* pGame, int nQuest)
{
    if (!pGame->quests)
        return nullptr;
    for (Quest* pQuest = pGame->quests->first; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == nQuest)
            return pQuest;
    }
    return nullptr;
}

inline void QUESTS_AddPlayerId(QuestPlayers_140429010* pPlayers, int nUnitId)
{
    if (pPlayers->nCount < 12)
    {
        pPlayers->nIds[pPlayers->nCount] = nUnitId;
        ++pPlayers->nCount;
    }
}

inline void SUNIT_AttachSound(Unit* pUnit, int nSound, Unit* pSoundUnit)
{
    D2_ASSERT(pUnit);
    pUnit->pSoundSync = pSoundUnit;
    pUnit->nSoundId = nSound;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
}

// 0x0000000140429010
int sub_0000000140429010(Game* game, Unit* player)
{
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)game, (Unit_14030DF30*)player);
    D2_ASSERT(pQuestFlags);

    if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 0))
        return 0;

    D2ActiveRoomStrc* room = UNITS_GetRoom(player);
    if (!room)
        return 0;

    if (room->data->level->id != 25)
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 5, 14);
        return 0;
    }
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 5, 13);
        QUESTRECORD_SetQuestState(pQuestFlags, 5, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, 5, 1);
        SUNIT_AttachSound(player, 0x2C, player);

        Quest* quest = QUESTS_GetQuestData(game, 5);
        if (!quest)
            return 0;

        QUESTS_AddPlayerId(&quest->tPlayers, UNITS_GetUnitId(player));
    }
    return 0;
}
