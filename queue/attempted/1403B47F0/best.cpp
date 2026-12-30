#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct Inventory;
struct Level
{
    char p000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char p00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    RoomData* data;                         // 0x18
};
struct D2DynamicPathStrc
{
    char p00[0x20];
    D2ActiveRoomStrc* pRoom;                // 0x20
};
struct D2StaticPathStrc
{
    D2ActiveRoomStrc* pRoom;                // 0x00
};
struct D2ItemDataStrc
{
    char p00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    unsigned int mode;                      // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char p018[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;
    };
    char p040[0x72];
    unsigned short nSoundId;                // 0x0B2
    char p0B4[4];
    D2UnitStrc* pSoundTarget;               // 0x0B8
    char p0C0[0x58];
    unsigned int dwDropItemCode;            // 0x118
    char p11C[8];
    unsigned int dwFlags;                   // 0x124
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};
struct Environment
{
    int index;                              // 0x00
    int width;                              // 0x04
    int frame;                              // 0x08
    char p0C[0x20];
    int rate;                               // 0x2C
    int count;                              // 0x30
    int active;                             // 0x34
};
struct D2DrlgActStrc
{
    char p00[8];
    Environment* pEnvironment;              // 0x08
};
struct D2QuestDataStrc
{
    int id;                                 // 0x000
    D2GameStrc* pGame;                      // 0x008
    char p010[1];
    unsigned char bNotIntro;                // 0x011
    char p012[2];
    unsigned char fState;                   // 0x014
    char p015[0xB];
    char pEx[0x2D0];                        // 0x020
    int nQuest;                             // 0x2F0
    char p2F4[0x1C];
    D2QuestDataStrc* next;                  // 0x310
};
struct D2Act2Quest3Strc
{
    char p00[2];
    unsigned char bDark;                    // 0x02
    char p03[1];
    unsigned char bObjectOpened;            // 0x04
    unsigned char bBookDropped;             // 0x05
    char p06[2];
    int nObjectMode;                        // 0x08
    int nObjectGUID;                        // 0x0C
    D2ActiveRoomStrc* pRoom;                // 0x10
    char p18[0x84];
    int nLevelId;                           // 0x9C
    int nToDrop;                            // 0xA0
};
struct D2Act2Quest2Strc
{
    char p00[0x24];
    int nScrolls;                           // 0x24
};
struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x00
    char p08[4];
    int bPickedSet;                         // 0x0C
    D2BitBufferStrc* pQuestFlags;           // 0x10
    char p18[0xC];
    D2SeedStrc pSeed;                       // 0x24
    unsigned char nState;                   // 0x2C
};
struct D2GameStrc
{
    char p000[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105[1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x89];
    D2DrlgActStrc** actII;                  // 0x190
    char p198[0x2040];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
};
struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2UnitStrc* pObject;                    // 0x08
    D2UnitStrc* pPlayer;                    // 0x10
};
typedef int (*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
extern int g_00000001418FFA2C;   // 0x00000001418FFA2C

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* ITEMS_FindQuestItem(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pArg, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
D2UnitStrc* DropItem(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, void* pDrop, int nPrefix, int bInitSeed);   // 0x00000001402E3B40
void Drop(D2ObjOperateFnStrc* pOp, int nObjects);   // 0x00000001403966E0
void sub_0000000140396460(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwCode, int nQuality);   // 0x0000000140396460
unsigned char DATATBLS_GetActFromLevel(unsigned char nItemsTxtVersion, int nLevelId);   // 0x0000000140212520
void ENVIRONMENT_UpdateLightIntensity(Environment* pEnvironment, int nLevelId, int nAct);   // 0x0000000140251E90
void QUESTS_StateDebug(D2GameStrc* pGame, const char* szMessage);   // 0x000000014031BB80
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, bool (*pfnCallback)(D2GameStrc*, D2QuestDataStrc*), int nTicks);   // 0x000000014031B570
int sub_00000001403B4700(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B4700
int sub_00000001403B3C40(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B3C40
int sub_0000000140320170(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140320170
int sub_00000001403B4550(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B4550
int sub_00000001403B3A10(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B3A10
int sub_00000001403B4670(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B4670
int sub_00000001403B3900(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001403B3900
bool sub_00000001403B4620(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001403B4620

inline unsigned int UNITS_GetMode(D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
inline int UNITS_GetUnitId(D2UnitStrc* pUnit) { if (!pUnit) return -1; return pUnit->dwUnitId; }
inline void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode)
{
    D2_ASSERT(pUnit);
    pUnit->dwDropItemCode = dwCode;
}
__forceinline D2ActiveRoomStrc* UNITS_GetRoom_Inline(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->pRoom;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->pRoom;
        return 0;
    }
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->level->id;
}
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}
inline int QUESTRECORD_GetBit(int nQuest, int nState) { return nQuest * 16 + nState; }
inline void QUESTRECORD_SetBit(unsigned char* pBuffer, long long nBit) { pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7]; }
inline void BITMANIP_Set(unsigned char* pBuffer, unsigned int nBit) {
pBuffer += nBit >> 3; *pBuffer |= g_dwBitMasks[nBit & 7];
}
inline void BITMANIP_Set2(void* pBuffer, int nBit) { ((unsigned char*)pBuffer)[nBit >> 3] |= g_dwBitMasks[nBit & 7]; }
__forceinline void BITMANIP_Set3(unsigned char* pBuffer, int nBit) { pBuffer[nBit >> 3] = (unsigned char)(pBuffer[nBit >> 3] | g_dwBitMasks[nBit & 7]); }
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    D2BitBufferStrc* pRecord = pQuestFlags;
    int nBit = QUESTRECORD_GetBit(nQuest, nState);
    unsigned char* pBuffer = pRecord->pBuffer;
    BITMANIP_Set(pBuffer, nBit);
}
inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    pQuestFlags->pBuffer[nBit >> 3] &= ~g_dwBitMasks[nBit & 7];
}
inline D2UnitStrc* ITEMS_FindQuestItem_Player(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    unsigned char nDifficulty = pGame->nDifficulty;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItem(pInventory, dwCode, nDifficulty);
}
inline void UNITS_SetSound(D2UnitStrc* pUnit, unsigned short nSound, D2UnitStrc* pTarget)
{
    D2_ASSERT(pUnit);
    pUnit->nSoundId = nSound;
    pUnit->pSoundTarget = pTarget;
    sub_0000000140262540(pUnit);
    pUnit->dwFlags |= 0x400;
}
inline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuest)
{
    if (pGame->pQuestControl)
    {
        for (D2QuestDataStrc* pQuest = pGame->pQuestControl->pLastQuest; pQuest; pQuest = pQuest->next)
        {
            if (pQuest->id == nQuest)
                return pQuest;
        }
    }
    return nullptr;
}
inline void ITEMS_SetIdentified(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwItemFlags |= 0x10;
}
inline void ACT2Q2_AddScrolls(D2QuestDataStrc* pQuestData, int nCount)
{
    D2QuestDataStrc* pQuest = QUESTS_GetQuestData(pQuestData->pGame, 9);
    if (pQuest)
    {
        D2Act2Quest2Strc* pEx = (D2Act2Quest2Strc*)pQuest->pEx;
        pEx->nScrolls += nCount;
    }
}
inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    if (pGame->pQuestControl)
        return &pGame->pQuestControl->pSeed;

    D2_ASSERT(pGame->pQuestControl);
    return nullptr;
}
inline unsigned long long RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return lSeed;
}
inline unsigned int RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            return (unsigned int)RollRandomNumber(pSeed) % nMax;
        return (unsigned int)RollRandomNumber(pSeed) & (nMax - 1);
    }
    return 0;
}
inline int RollRange(D2SeedStrc* pSeed, int nMin, int nMax) { return RollLimitedRandomNumber(pSeed, nMax - nMin) + nMin; }
inline Environment* DUNGEON_GetEnvironment(D2DrlgActStrc* pAct)
{
    D2_ASSERT(pAct);
    return pAct->pEnvironment;
}
inline void ENVIRONMENT_SetCycleIndex(unsigned char nVersion, D2DrlgActStrc* pAct)
{
    Environment* pEnvironment = DUNGEON_GetEnvironment(pAct);
    D2_ASSERT(pEnvironment);
    pEnvironment->index = 2;
    pEnvironment->frame = 0;
    pEnvironment->width = g_00000001418FFA2C;
    int nAct = DATATBLS_GetActFromLevel(nVersion, 0);
    ENVIRONMENT_UpdateLightIntensity(pEnvironment, 0, nAct);
    pEnvironment->active = 0;
}
inline void ENVIRONMENT_StopEclipse(unsigned char nVersion, D2DrlgActStrc* pAct)
{
    Environment* pEnvironment = DUNGEON_GetEnvironment(pAct);
    pEnvironment->count = 0;
    pEnvironment->rate = 128;
    ENVIRONMENT_SetCycleIndex(nVersion, pAct);
}
inline void ACT2Q3_UpdateLight(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    if (pGame->actII[1])
    {
        D2Act2Quest3Strc* pEx = (D2Act2Quest3Strc*)pQuestData->pEx;
        pEx->bDark = 0;
        D2DrlgActStrc* pAct = pGame->actII[1];
        ENVIRONMENT_StopEclipse(pGame->nItemsTxtVersion, pAct);
        SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_00000001403B3C40);
    }
}
inline void QUESTS_SetState(D2QuestDataStrc* pQuestData, int nState)
{
    char szMessage[128];
    pQuestData->fState = (unsigned char)nState;
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
inline void QUESTS_IterateAll(D2GameStrc* pGame, SUNIT_IterateCallback pfn) { SUNIT_IterateUnitsOfType(pGame, 0, nullptr, pfn); }
inline void QUESTS_UpdateStatus(D2GameStrc* pGame, unsigned char nState)
{
    pGame->pQuestControl->nState = nState;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_0000000140320170);
}
inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2QuestInfoStrc* pQuestHead = pGame->pQuestControl;
    D2_ASSERT(pQuestHead->bPickedSet);
    QUESTRECORD_SetQuestState(pQuestHead->pQuestFlags, nQuest, nState);
}

inline void ACT2Q3_Notify(D2QuestDataStrc* pQuestData) { SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403B3900); }

// The chest with Horadric scroll of act 2.
// 0x00000001403B47F0
int sub_00000001403B47F0(D2ObjOperateFnStrc* pOp, int nOperate)
{
    if (UNITS_GetMode(pOp->pObject))
        return 0;
    D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pOp->pGame, pOp->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 11, 1) || QUESTRECORD_GetQuestState(pQuestFlags, 11, 0))
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, 10, 0) || ITEMS_FindQuestItem_Player(pOp->pGame, pOp->pPlayer, 0x20706976) || ITEMS_FindQuestItem_Player(pOp->pGame, pOp->pPlayer, 0x20747368))
        {
            UNITS_SetSound(pOp->pPlayer, 20, pOp->pPlayer);
            return 0;
        }
    }

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 10);
    D2Act2Quest3Strc* pEx = (D2Act2Quest3Strc*)pQuestData->pEx;
    UNITS_ChangeAnimMode(pOp->pObject, 1);
    pEx->nObjectMode = 2;
    pEx->nToDrop = 0;
    pEx->bObjectOpened = 1;
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->pPlayer, sub_00000001403B4700);

    int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pOp->pObject));
    int nItemLevel = nLevelId;
    UNITS_SetDropItemCode(pOp->pObject, 0x20706976);
    for (int i = 0; i < pEx->nToDrop; ++i)
    {
        D2UnitStrc* pItem = DropItem(pOp->pGame, pOp->pObject, 7, &nItemLevel, nullptr, 0, 0);
        if (pItem)
        {
            ITEMS_SetIdentified(pItem);
            ACT2Q2_AddScrolls(pQuestData, 1);
        }
    }
    Drop(pOp, 4);

    int nGold = RollRange(QUESTS_GetGlobalSeed(pOp->pGame), 5, 10);
    for (int i = 0; i < nGold; ++i)
        sub_0000000140396460(pOp->pGame, pOp->pObject, 0x20646C67, 2);

    if (!pQuestData->bNotIntro)
        return 1;

    pEx->pRoom = UNITS_GetRoom_Inline(pOp->pObject);
    pEx->nLevelId = DUNGEON_GetLevelIdFromRoom(pEx->pRoom);
    pEx->bBookDropped = 1;
    pEx->nObjectGUID = UNITS_GetUnitId(pOp->pObject);
    pEx->bObjectOpened = 1;
    ACT2Q3_UpdateLight(pQuestData->pGame, pQuestData);
    QUESTS_StateDebug(pQuestData->pGame, "Finished quest");
    QUESTS_SetState(pQuestData, 4);
    QUESTS_UpdateStatus(pQuestData->pGame, 6);
    if (!QUESTRECORD_GetQuestState(pQuestFlags, 11, 0))
    {
        QUESTRECORD_SetQuestState(pQuestFlags, 11, 1);
        QUESTRECORD_SetQuestState(pQuestFlags, 11, 13);
        QUESTRECORD_ClearQuestState(pQuestFlags, 11, 14);
    }
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->pObject, sub_00000001403B4550);
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->pObject, sub_00000001403B3A10);
    SUNIT_IterateUnitsOfType(pOp->pGame, 0, pOp->pObject, sub_00000001403B4670);
        QUESTS_SetGlobalState(pOp->pGame, pQuestData->nQuest, 13);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001403B3900);
    QUESTS_CreateTimer(pQuestData, sub_00000001403B4620, 10);
    return 1;
}
