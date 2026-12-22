// Counts a room being filled into its level's monster region, and says whether monsters may be placed in it: not in a room
// that is barred, not without a level or monsters, and not in the Chaos Sanctuary while its quest holds them back.
#include "D2Assert.h"

struct Level_140361370
{
    int n00;                                // 0x000
    unsigned int dwFlags;                   // 0x004
    char unk0x008[0x1F0];
    int nLevelId;                           // 0x1F8
};
struct DrlgRoom_140361370
{
    char unk0x00[0x50];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x3C];
    Level_140361370* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    DrlgRoom_140361370* pDrlgRoom;          // 0x18
};
struct Region_140361370
{
    unsigned char nAct;                     // 0x000
    char unk0x001[3];
    int nActiveRooms;                       // 0x004
    int n08;                                // 0x008
    int nRooms;                             // 0x00C
    int nRooms10;                           // 0x010
    int nFilled;                            // 0x014
    char unk0x018[0x2AC];
    int nMonsters;                          // 0x2C4
};
struct Quest_140361370
{
    int nQuestId;                           // 0x000
    char unk0x004[0x2F];
    bool bActive;                           // 0x033
    char unk0x034[0x2DC];
    Quest_140361370* pNext;                 // 0x310
};
struct QuestControl_140361370
{
    Quest_140361370* pFirst;                // 0x00
};
struct Holder_14023D330;
struct Game_140361370
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x89];
    Holder_14023D330** ppActs;              // 0x0190
    char unk0x0198[0x38];
    Region_140361370* apRegions[1025];      // 0x01D0
    QuestControl_140361370* pQuestControl;  // 0x21D8
};
int sub_000000014023D330(void* a, Holder_14023D330* pHolder, int nId);   // 0x000000014023D330

inline Holder_14023D330* GetAct(Game_140361370* pGame, unsigned char nAct)
{
    return pGame->ppActs[nAct];
}
inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}
inline bool IsNew(D2ActiveRoomStrc* pRoom)
{
    if (pRoom->pDrlgRoom && pRoom->pDrlgRoom->pLevel)
        return (pRoom->pDrlgRoom->pLevel->dwFlags >> 6) & 1;
    return false;
}
inline void ClearNew(D2ActiveRoomStrc* pRoom)
{
    if (pRoom->pDrlgRoom && pRoom->pDrlgRoom->pLevel)
        pRoom->pDrlgRoom->pLevel->dwFlags &= ~0x40u;
}
inline unsigned int IsBarred(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom->pDrlgRoom);
    return pRoom->pDrlgRoom->dwFlags & 0x800000;
}
inline Quest_140361370* GetQuest(Game_140361370* pGame, int nQuestId)
{
    if (!pGame->pQuestControl)
        return nullptr;
    for (Quest_140361370* pQuest = pGame->pQuestControl->pFirst; pQuest; pQuest = pQuest->pNext)
    {
        if (pQuest->nQuestId == nQuestId)
            return pQuest;
    }
    return nullptr;
}

// 0x0000000140361370
int sub_0000000140361370(Game_140361370* pGame, D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = GetLevelId(pRoom);
    Region_140361370* pRegion = pGame->apRegions[nLevelId];
    if (!pRegion)
        return 0;
    ++pRegion->nActiveRooms;
    if (pRegion->nRooms < 0)
    {
        pRegion->nRooms = sub_000000014023D330((void*)(unsigned long long)pGame->nVersion, GetAct(pGame, pRegion->nAct), nLevelId);
        ClearNew(pRoom);
    }
    else if (IsNew(pRoom))
    {
        pRegion->nRooms10 = sub_000000014023D330((void*)(unsigned long long)pGame->nVersion, GetAct(pGame, pRegion->nAct), nLevelId);
        ClearNew(pRoom);
    }
    if (IsBarred(pRoom))
        return 0;
    if (!pRoom->pDrlgRoom->pLevel->nLevelId)
        return 0;
    ++pRegion->nFilled;
    if (!pRegion->nMonsters || !pRegion->nRooms)
        return 0;
    if (pRoom->pDrlgRoom->pLevel->nLevelId == 108)
    {
        Quest_140361370* pQuest = GetQuest(pGame, 23);
        if (pQuest && pQuest->bActive)
            return 0;
    }
    return 1;
}
