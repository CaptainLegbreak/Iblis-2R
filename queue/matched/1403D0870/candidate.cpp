#include "D2Assert.h"

struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2SeedStrc
{
};

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2QuestInfoStrc
{
    D2BitBufferStrc* pQuestFlags;           // 0x010
};

struct D2GameStrc
{
    char p000[0x104];
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x20D1];
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x4];
    char p018[0x10];
    char p030[0xA8];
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
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
};

D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the same objects under the type names this unit uses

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

inline unsigned int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
// iblis: differs the same object under the type this unit uses
typedef int (*UnitCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);

D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, UnitCallback pfnCallback);   // 0x000000014032D5F0
// iblis: differs the same objects under the type names this unit uses

inline void QUESTS_UnitIterate(D2QuestDataStrc* pQuestData, unsigned char nState, D2UnitStrc* pUnit, UnitCallback pfnCallback)
{
    pQuestData->nState = nState;
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, pUnit, pfnCallback);
}

struct D2Act1Quest5Strc
{
    int nUnitGUIDs1[12];                    // 0x000
    unsigned short nUnitCount1;             // 0x030
    int nUnitGUIDs2[12];                    // 0x034
    unsigned short nUnitCount2;             // 0x064
    char p066[0xB4];
    bool bTriggerSeqFilter;                 // 0x11A
    bool bTowerTomeActivated;               // 0x11B
};

int ACT1Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403D0700
int ACT1Q5_UnitIterate_UpdateQuestStateFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001403D0770

inline bool ACT1Q5_RemovePendingGUID(D2Act1Quest5Strc* pQuestDataEx, int nUnitGUID)
{
    for (int i = 0; i < pQuestDataEx->nUnitCount2; ++i)
    {
        if (pQuestDataEx->nUnitGUIDs2[i] == nUnitGUID)
        {
            if (i != pQuestDataEx->nUnitCount2 - 1)
                pQuestDataEx->nUnitGUIDs2[i] = pQuestDataEx->nUnitGUIDs2[pQuestDataEx->nUnitCount2 - 1];
            --pQuestDataEx->nUnitCount2;
            return true;
        }
    }
    return false;
}

// ACT1Q5_Callback11_ScrollMessage (1.14d, body from Iblis-Codex): the tower tome is read, or an NPC has spoken about the Countess.
// 0x00000001403D0870
void ACT1Q5_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nMsgId = pQuestArg->nMessageIndex;
    const unsigned short nNpcId = pQuestArg->nNPCNo;
    D2Act1Quest5Strc* pQuestDataEx = GetDataEx<D2Act1Quest5Strc>(pQuestData);

    if (nMsgId == 127 && pQuestData->bNotIntro)
    {
        bool bUpdateQuestStateFlags = false;
        if (pQuestDataEx->bTowerTomeActivated == 1)
        {
            if (pQuestData->nState < 1)
            {
                bUpdateQuestStateFlags = true;
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 1, nullptr, reinterpret_cast<UnitCallback>(ACT1Q5_UnitIterate_StatusCyclerEx));
            }

            if (pQuestData->nState == 3)
            {
                bUpdateQuestStateFlags = true;
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 2, nullptr, reinterpret_cast<UnitCallback>(ACT1Q5_UnitIterate_StatusCyclerEx));
                if (pQuestData->fState < 3)
                    QUESTS_StateDebug_Inline(pQuestData, 3);
            }
        }

        if (pQuestData->fState < 2)
        {
            QUESTS_StateDebug_Inline(pQuestData, 2);
            bUpdateQuestStateFlags = true;
        }

        if (bUpdateQuestStateFlags)
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT1Q5_UnitIterate_UpdateQuestStateFlags);
    }

    if ((nNpcId == 154 || nNpcId == 150 || nNpcId == 265 || nNpcId == 155 || nNpcId == 148 || nNpcId == 147)
        && (nMsgId == 144 || nMsgId == 140 || nMsgId == 145 || nMsgId == 141 || nMsgId == 143 || nMsgId == 142))
    {
        D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
        if (QUESTRECORD_GetQuestState(pQuestFlags, 5, 13) && pQuestDataEx->bTriggerSeqFilter)
        {
            pQuestDataEx->bTriggerSeqFilter = false;
            QUESTS_StateDebug_Inline(pQuestData, 5);
            pQuestData->pfSeqFilter(pQuestData);
        }

        const int nUnitId = UNITS_GetUnitId(pQuestArg->pPlayer);
        for (int i = 0; i < pQuestDataEx->nUnitCount2; ++i)
        {
            if (pQuestDataEx->nUnitGUIDs2[i] == nUnitId)
            {
                if (ACT1Q5_RemovePendingGUID(pQuestDataEx, nUnitId) && pQuestDataEx->nUnitCount1 < 12)
                {
                    pQuestDataEx->nUnitGUIDs1[pQuestDataEx->nUnitCount1] = nUnitId;
                    ++pQuestDataEx->nUnitCount1;
                }
                break;
            }
        }
    }
}
