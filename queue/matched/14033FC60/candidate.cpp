#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct Inventory;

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
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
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
    char p00C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0xA8];
    D2GameStrc* pUnkD8;                     // 0x0D8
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

Inventory* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same objects under the type names this unit uses
D2UnitStrc* ITEMS_FindQuestItemInInventory(Inventory* pInventory, unsigned int dwCode, unsigned char nDifficulty);   // 0x00000001402E4180

// 0x0000000141578EC0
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

inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned int dwCode)
{
    const unsigned char nDifficulty = pGame->nSlot;
    Inventory* pInventory = sub_0000000140236970(pPlayer);
    return ITEMS_FindQuestItemInInventory(pInventory, dwCode, nDifficulty);
}

unsigned short sub_00000001403330E0(void* pGame, D2UnitStrc* pPlayer);   // 0x00000001403330E0

struct D2Act5Quest3Strc
{
    char p000[0xD8];
    int nDefrostPotionsInGame;              // 0x0D8
    char p0DC[0x6];
    bool bDefrostPotionAcquired;            // 0x0E2
};

void IterateParty(D2GameStrc* pGame, unsigned short nPartyId, int (*pfnCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit), void* pArg);   // 0x0000000140332B40
void sub_000000014033FBE0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014033FBE0
// iblis: differs the same objects under the type names this unit uses

inline unsigned short SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return sub_00000001403330E0(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

inline bool ACT5Q3_HasDefrostPotion(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer)
{
    if (ITEMS_FindQuestItem(pQuest->pGame, pPlayer, 0x20656369))
        return true;

    D2Act5Quest3Strc* pQuestDataEx = GetDataEx<D2Act5Quest3Strc>(pQuest);
    const unsigned short nPartyId = SUNIT_GetPartyId(pPlayer);
    if (nPartyId == 0xFFFF)
        return false;

    pQuestDataEx->bDefrostPotionAcquired = false;
    IterateParty(pQuest->pGame, nPartyId, reinterpret_cast<int (*)(D2GameStrc*, D2UnitStrc*)>(sub_000000014033FBE0), nullptr);
    return pQuestDataEx->bDefrostPotionAcquired;
}

// ACT5Q3_StatusFilterCallback (1.14d, body from Iblis-Codex): the state the quest log shows for Anya's rescue.
// 0x000000014033FC60
bool ACT5Q3_StatusFilterCallback(D2QuestDataStrc* pQuest, D2UnitStrc* pPlayer, D2BitBufferStrc* pGlobalFlags, D2BitBufferStrc* pFlags, unsigned char* pStatus)
{
    *pStatus = 0;
    if (QUESTRECORD_GetQuestState(pFlags, 37, 0))
        return true;

    if (QUESTRECORD_GetQuestState(pFlags, 37, 1) || QUESTRECORD_GetQuestState(pFlags, 37, 13))
    {
        if (QUESTRECORD_GetQuestState(pFlags, pQuest->nQuest, 8) && !QUESTRECORD_GetQuestState(pFlags, pQuest->nQuest, 9))
        {
            *pStatus = 6;
            return true;
        }

        if (!QUESTRECORD_GetQuestState(pFlags, pQuest->nQuest, 8))
        {
            *pStatus = 5;
            return true;
        }

        *pStatus = 13;
        return true;
    }

    if (!pQuest->bNotIntro)
        return true;

    if (ACT5Q3_HasDefrostPotion(pQuest, pPlayer))
    {
        *pStatus = 4;
        return true;
    }

    if (QUESTRECORD_GetQuestState(pFlags, 37, 14))
        *pStatus = 12;
    else if (pQuest->fState < 5)
        *pStatus = pQuest->nState;

    return true;
}
