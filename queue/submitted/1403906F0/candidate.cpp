#include "D2Assert.h"

struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ActiveRoomStrc;
struct D2ClientStrc;

struct D2CoordStrc
{
    int nX;                                 // 0x000
    int nY;                                 // 0x004
};

struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};

struct D2StaticPathStrc
{
    char p000[0x10];
    D2CoordStrc tCoord;                     // 0x010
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

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
    char p018[0xC];
    D2SeedStrc pSeed;                       // 0x024
    unsigned char n2C;                      // 0x02C
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x1];
    int dwLadder;                           // 0x108
    char p10C[0x64];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int nAnimMode;                          // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x98];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
// iblis: differs the same objects under the type names this unit uses

// 0x000000014165ABB0
const unsigned int g_dwBitMasks[32] =
{
    0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80,
    0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
    0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000,
    0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
};

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const long long nBit = static_cast<long long>(16 * nQuest) + nState;
    pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

inline unsigned long long SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return lSeed;
}

typedef int (*UnitCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x0000000140378CE0
// iblis: differs the same objects under the type names this unit uses

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, D2UnitStrc* pUnit, UnitCallback pfnCallback)
{
    pQuestData->nState = nState;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pUnit, pfnCallback);
}

struct D2DrlgRoomStrc
{
    char p000[0x50];
    unsigned int dwFlags;                   // 0x050
};
struct D2ActiveRoomStrc
{
    char p000[0x18];
    D2DrlgRoomStrc* data;              // 0x018
};
struct D2Act5Quest6Strc
{
    char p000[0x88];
    int nCompletions;                       // 0x088
    D2ActiveRoomStrc* pRoom;                // 0x090
};
struct Defaults_1402C4160 { char aData[0x50]; };
struct DropResult_14032E0A0
{
    int n0;
    int n4;
};
#pragma pack(push, 1)
struct D2GSPacketSrv5A
{
    unsigned char nHeader;                  // 0x00
    unsigned char nType;                    // 0x01
    unsigned char nParam;                   // 0x02
    int dwParam;                            // 0x03
    char aText[0x1B];                       // 0x07
};
#pragma pack(pop)
int sub_000000014036B560(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014036B560
int sub_000000014038FA60(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014038FA60
int sub_00000001403905A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x00000001403905A0
int sub_00000001403903A0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403903A0
int sub_0000000140390430(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140390430
int sub_0000000140390490(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140390490
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
Defaults_1402C4160* sub_00000001402C4160(unsigned char nVersion, int nIndex);   // 0x00000001402C4160
int sub_000000014032E0A0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue, char* szBuffer, void* pResult);   // 0x000000014032E0A0
void sub_000000014030CFD0(D2GameStrc* pGame, UnitCallback pfnCallback, D2UnitStrc* pUnit, void* pArg);   // 0x000000014030CFD0
void sub_000000014033F8A0();   // 0x000000014033F8A0
void sub_0000000140339200(D2GameStrc* pGame);   // 0x0000000140339200
// iblis: differs the same object, seen through the types this unit names
struct Entry_1402C3970;
Entry_1402C3970* sub_00000001402C32C0(int nIndex);   // 0x00000001402C32C0
void sub_0000000140338EA0(D2GameStrc* pGame, Entry_1402C3970* pEntry, unsigned char nKind);   // 0x0000000140338EA0
void sub_000000014033F8E0(D2GameStrc* pGame);   // 0x000000014033F8E0
D2UnitStrc* sub_00000001403AF9F0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel, int nArg5, int nMissile, int nX, int nY);   // 0x00000001403AF9F0
// iblis: differs the same object, seen through the types this unit names

inline unsigned int min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

inline void QUESTS_TriggerFX(D2GameStrc* pGame, int n2C)
{
    pGame->pQuestControl->n2C = n2C;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, (UnitCallback)sub_000000014036B560);
}

inline int PATH_GetX(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosX : 0;
}

inline int PATH_GetY(D2DynamicPathStrc* pPath)
{
    return pPath ? pPath->wPosY : 0;
}

inline int CLIENTS_GetUnitX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetX(pUnit->pDynamicPath);
        return 0;
    }
}

inline int CLIENTS_GetUnitY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tCoord.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetY(pUnit->pDynamicPath);
        return 0;
    }
}

inline D2SeedStrc* QUESTS_GetGlobalSeed(D2GameStrc* pGame)
{
    D2_ASSERT(pGame->pQuestControl);
    return &pGame->pQuestControl->pSeed;
}

typedef unsigned int U;
inline U OBJECTS_RollRandomNumber(D2SeedStrc* pSeed, int nMin, U nMax)
{
    if ((U)nMax <= (U)nMin)
        return nMin;
    const int nRange = nMax - nMin;
    if (((int)nRange - 1) & nRange)
        return (U)SEED_RollRandomNumber(pSeed) % (U)nRange + nMin;
    return ((U)SEED_RollRandomNumber(pSeed) & (nRange - 1)) + nMin;
}

inline void ITEMS_DropGoldPile(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nValue)
{
    char aBuffer[256];
    DropResult_14032E0A0 tResult;
    sub_000000014032E0A0(pGame, pUnit, nValue, aBuffer, &tResult);
}

inline void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuest, int nState)
{
    D2_ASSERT(pGame->pQuestControl->bPickedSet);
    QUESTRECORD_SetQuestState(pGame->pQuestControl->pQuestFlags, nQuest, nState);
}

// non-original: a one-member struct by value, for the register order.
template <typename T_> struct Hold_1403906F0 { T_ p; };

// Rewards the players for the death of the act's last monster, drops its gold and starts its end effects.
// Adapted from Iblis-Codex ACT5Q6_Callback08_MonsterKilled (Source/D2Game/Quests/a5q6.cpp).
// 0x00000001403906F0
void ACT5Q6_Callback08_MonsterKilled(Hold_1403906F0<D2QuestDataStrc*> p_pQuestData, Hold_1403906F0<D2QuestArgStrc*> p_pQuestArg)
{
    D2QuestDataStrc* pQuestData = p_pQuestData.p;
    D2QuestArgStrc* pQuestArg = p_pQuestArg.p;
    D2Act5Quest6Strc* pQuestDataEx = GetDataEx<D2Act5Quest6Strc>(pQuestData);
    QUESTS_TriggerFX(pQuestData->pGame, 19);
    if (pQuestData->bNotIntro)
    {
        bool bDropGold = false;
        bool bNotify = false;
        pQuestDataEx->pRoom = UNITS_GetRoom(pQuestArg->pTarget);
        if (!pQuestDataEx->pRoom)
            return;
        QUESTS_UnitIterate(pQuestData, 4, nullptr, (UnitCallback)sub_000000014038FA60);
        if (pQuestArg->pPlayer)
        {
            if (pQuestData->bNotIntro && !QUESTRECORD_GetQuestState(sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer), 40, 0))
            {
                bDropGold = true;
                D2GameStrc* pGame = pQuestArg->pGame;
                if (pGame->nItemsTxtVersion != 1)
                {
                    const int nLadder = pGame->dwLadder;
                    Defaults_1402C4160* pDefaults = sub_00000001402C4160(pGame->nItemsTxtVersion, pGame->nSlot);
                    if (pDefaults && ((nLadder && pDefaults->aData[0]) || (!nLadder && pDefaults->aData[1])))
                        bNotify = true;
                }
            }
            pQuestDataEx->nCompletions = 0;
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, (UnitCallback)sub_00000001403905A0);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, (UnitCallback)sub_00000001403903A0);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, (UnitCallback)sub_0000000140390430);
            SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, (UnitCallback)sub_0000000140390490);
            QUESTS_SetGlobalState(pQuestData->pGame, 40, 13);
            if (bDropGold)
            {
                const unsigned int nGoldMin = 6000 * pQuestData->pGame->nSlot + 1500;
                const unsigned int nGoldMax = min(6000u * pQuestData->pGame->nSlot + 3000, 65535u);
                for (int i = 0; i < pQuestDataEx->nCompletions; ++i)
                    ITEMS_DropGoldPile(pQuestData->pGame, pQuestArg->pTarget, OBJECTS_RollRandomNumber(QUESTS_GetGlobalSeed(pQuestData->pGame), nGoldMin, nGoldMax));
            }
            if (bNotify)
            {
                D2GSPacketSrv5A tPacket = {};
                tPacket.nHeader = 0x5A;
                tPacket.nType = 0x13;
                tPacket.dwParam = 0;
                sub_000000014030CFD0(pQuestArg->pGame, (UnitCallback)sub_000000014033F8A0, reinterpret_cast<D2UnitStrc*>(&tPacket), nullptr);
                sub_0000000140339200(pQuestArg->pGame);
                if (Entry_1402C3970* pEntry = sub_00000001402C32C0(0))
                    sub_0000000140338EA0(pQuestArg->pGame, pEntry, 1);
                sub_000000014033F8E0(pQuestArg->pGame);
            }
        }
        if (pQuestData->fState != 5)
            pQuestData->fState = 5;
    }
    D2UnitStrc* pMissile = sub_00000001403AF9F0(pQuestArg->pGame, pQuestArg->pTarget, 0, 1, -1, 625, CLIENTS_GetUnitX(pQuestArg->pTarget), CLIENTS_GetUnitY(pQuestArg->pTarget));
    if (pMissile)
    {
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pMissile);
        if (pRoom)
            pRoom->data->dwFlags |= 0x400000;
    }
}
