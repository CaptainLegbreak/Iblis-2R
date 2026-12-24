#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

struct PlayerData_14033DBC0
{
    char unk0x00[0xF0];
    D2UnitStrc* pBound;                     // 0xF0
    int nOwnerId;                           // 0xF8
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwMode;                             // 0x00C
    PlayerData_14033DBC0* pPlayerData;      // 0x010
    char unk0x018[0x160 - 0x18];
    D2UnitStrc* pRoomNext;                  // 0x160
    char unk0x168[0x278 - 0x168];
    D2UnitStrc* pBoundUnit;                 // 0x2A8, on the bound object
};

struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x38];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x64];
    D2UnitStrc* pUnitFirst;                 // 0xA8
};

struct D2QuestDataStrc
{
    int id;                           // 0x000
    char unk0x004[0x103 - 0x4];
    bool bRemoved;                          // 0x103
    char unk0x104[0x310 - 0x104];
    D2QuestDataStrc* next;                 // 0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;                // 0x00
};

struct D2GameStrc
{
    char unk0x0000[0x21D8];
    D2QuestInfoStrc* pQuestInfo;            // 0x21D8
};

struct ModeChange
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    D2UnitStrc* pUnit;                      // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140354090(D2UnitStrc* pUnit, bool bValue);   // 0x0000000140354090
void sub_000000014038CB80(D2UnitStrc* pUnit, int nMode, ModeChange* pChange);   // 0x000000014038CB80
void sub_000000014038C4A0(D2GameStrc* pGame, ModeChange* pChange, int nArg3);   // 0x000000014038C4A0

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}

inline int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int id)
{
    if (!pGame->pQuestInfo)
        return nullptr;
    for (D2QuestDataStrc* pQuest = pGame->pQuestInfo->pLastQuest; pQuest; pQuest = pQuest->next)
    {
        if (pQuest->id == id)
            return pQuest;
    }
    return nullptr;
}

// Counts the players near the unit that are bound to it.
__forceinline unsigned long long CountBound_14033DBC0(D2UnitStrc* pUnit)
{
    unsigned long long nCount = 0;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    D2_ASSERT(pRoom);
    unsigned int nNear = pRoom->nNumRooms;
    D2ActiveRoomStrc** ppNear = pRoom->ppRoomList;
    for (unsigned int i = 0; i < nNear; ++i)
    {
        D2ActiveRoomStrc* pNear = ppNear[i];
        D2_ASSERT(pNear);
        for (D2UnitStrc* p = pNear->pUnitFirst; p; p = p->pRoomNext)
        {
            if (p->dwUnitType == 0)
            {
                PlayerData_14033DBC0* pData = p->pPlayerData;
                if (pData->pBound && pData->pBound->pBoundUnit == p)
                {
                    int nId = -1;
                    if (pUnit)
                        nId = pUnit->dwUnitId;
                    if (pData->nOwnerId == nId)
                        ++nCount;
                }
            }
        }
    }
    return nCount;
}

// ACT5Q3_RemoveDrehyaIced (Iblis-Codex): puts the iced Drehya into mode 12 once no player near is bound to it.
// 0x000000014033DBC0
int sub_000000014033DBC0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if ((unsigned short)UNITS_GetClassId(pUnit) == 0x20F)
    {
        unsigned long long nCount = CountBound_14033DBC0(pUnit);
        sub_0000000140354090(pUnit, true);
        if (!nCount)
        {
        ModeChange tChange;
        sub_000000014038CB80(pUnit, 12, &tChange);
        sub_000000014038C4A0(pGame, &tChange, 1);
        if (D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pGame, 33))
            pQuest->bRemoved = true;
        }
        return 1;
    }
    return 0;
}
