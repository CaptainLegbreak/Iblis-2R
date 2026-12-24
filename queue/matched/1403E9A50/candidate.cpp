#include "D2Assert.h"
// Ported from D2R 93847 0x00000001405E8400 by tools/port93847.py (pair: shared callees, high). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140325990, 0x0000000140325C00, 0x0000000140325C50, 0x000000014034A330, 0x00000001405181C0, 0x00000001404A9F70, 0x0000000140518E80, 0x00000001405E8860
// INLINE? 0x0000000140325990 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325990.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140325C00 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325C00.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140325C50 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325C50.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x000000014034A330 has no pair here, and 93847 verified it: refs/d2r93847/inline/14034A330.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x00000001405181C0 has no pair here, and 93847 verified it: refs/d2r93847/inline/1405181C0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140518220 has no pair here, and 93847 verified it: refs/d2r93847/inline/140518220.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// 0x00000001403E9A50  Source/D2Game/Quests/a4q3.cpp
// Adapted from Iblis-Codex ACT4Q3_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a4q3.cpp) and D2MOO (MIT):
// Hell's Forge messages from Cain (246): 678 activates, 679 hands out the soulstone, 680 completes.
struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];unsigned short count;
};

struct D2Act4Quest3Strc
{
    char _unk0x00[0x2];
    unsigned char bCainActivated;                    // +0x02
    char _unk0x03[0x19];
    unsigned char bSoulstoneAcquired;                // +0x1C
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char nState;                        // +0x13
    unsigned char nInitNo;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act4Quest3Strc tQuestDataEx;                   // +0x20
    char _unk0x3D[0x1AB];
    D2QuestGUIDStrc players;               // +0x1E8
    char _unk0x26C[0x4];
    QUESTCALLBACK apfCallbacks[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuest;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfnCallback;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct D2BitBufferStrc{unsigned char* pBuffer;};
struct Owner_1402C4E80;struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80*,Unit_1402C4E80*); // 0x00000001402C4E80
const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x0000000141578EC0
const int g_dwInvBitMasks[32]={0xfffffffeu,0xfffffffdu,0xfffffffbu,0xfffffff7u,0xffffffefu,0xffffffdfu,0xffffffbfu,0xffffff7fu,0xfffffeffu,0xfffffdffu,0xfffffbffu,0xfffff7ffu,0xffffefffu,0xffffdfffu,0xffffbfffu,0xffff7fffu,0xfffeffffu,0xfffdffffu,0xfffbffffu,0xfff7ffffu,0xffefffffu,0xffdfffffu,0xffbfffffu,0xff7fffffu,0xfeffffffu,0xfdffffffu,0xfbffffffu,0xf7ffffffu,0xefffffffu,0xdfffffffu,0xbfffffffu,0x7fffffffu}; // 0x0000000141578E10
__forceinline int BITMANIP_GetBitState(unsigned char* p, int n) { return p[n >> 3] & g_dwBitMasks[n & 7]; }
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p, int quest, int state) { D2_ASSERT(p); int nBase = 16 * quest; return BITMANIP_GetBitState(p->pBuffer, (long long)nBase + state) != 0; }
__forceinline void BITMANIP_SetBitState(unsigned char* p, int n) { p[n >> 3] |= g_dwBitMasks[n & 7]; }
__forceinline void QUESTRECORD_SetQuestState(D2BitBufferStrc* p, int quest, int state) { D2_ASSERT(p); int nBase = 16 * quest; BITMANIP_SetBitState(p->pBuffer, (long long)nBase + state); }
__forceinline void BITMANIP_MaskBitState(unsigned char* p, int n) { p[n >> 3] &= g_dwInvBitMasks[n & 7]; }
__forceinline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* p, int quest, int state) { D2_ASSERT(p); int nBase = 16 * quest; BITMANIP_MaskBitState(p->pBuffer, (long long)nBase + state); }
struct D2UnitStrc{int type;int cls;int id;};
inline int UNITS_GetUnitId(D2UnitStrc* unit,const char*,int) { int nId = -1; if (unit) nId = unit->id; return nId; }
struct Quest;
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
struct Owner_14031C510;
void IteratePlayers(Owner_14031C510*, int, void*, int(*)(D2GameStrc*,D2UnitStrc*,void*), char); // 0x000000014031C510
void sub_0000000140320230(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x0000000140320230
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* list, int id) { if(list->count>=32)return;for(int i=0;i<list->count;++i){if(list->nPlayerGUIDs[i]==id)return;}list->nPlayerGUIDs[list->count]=id;++list->count; }
int Callback(D2GameStrc*, D2UnitStrc*); // 0x00000001403E8F40
D2UnitStrc* sub_000000014031E2A0(D2GameStrc*,D2UnitStrc*,unsigned,int,int,int); // 0x000000014031E2A0
// iblis: differs the call here tests the item it returns
struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    bool bValue;
    bool bHasValue;
};

void QUESTS_DeleteItemEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x000000014031BC90
// iblis: differs its last parameter is an optional flag passed by reference: the call builds one on the stack with only its second byte written

// 0x00000001403E9A50
void ACT4Q3_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_00000001402C4E80((Owner_1402C4E80*)pGame,(Unit_1402C4E80*)pPlayer);
    D2Act4Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (nNPCNo == 246)
    {
        if (nMessageIndex == 678)
        {
            pQuestDataEx->bCainActivated = 1;
            QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 2);
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 679)
        {
            if (sub_000000014031E2A0(pQuestArg->pGame, pQuestArg->pPlayer, ' ssm', 0, 2, 0))
            {
                pQuestDataEx->bCainActivated = 1;
                if (pQuestData->nInitNo < 2)
                {
                    QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 2);
                }

                pQuestDataEx->bSoulstoneAcquired = 1;
                sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
        else if (nMessageIndex == 680)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 1))
            {
                if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuest, 13) && pQuestData->nInitNo != 5)
                {
                    pQuestData->nStatusFlags = 0;
                    IteratePlayers(reinterpret_cast<Owner_14031C510*>(pQuestData), 13, 0, reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(Callback), false);
                    QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 5);
                    pQuestData->pfnCallback(pQuestData);
                }

                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' hfh', D2OptionalBoolStrc());
                QUESTS_DeleteItemEx(pQuestArg->pGame, pQuestArg->pPlayer, ' ssm', D2OptionalBoolStrc());
                QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuest, 0);
                QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuest, 1);
                QUESTS_AddPlayerGUID(&pQuestData->players, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a4q3.cpp", 416));
                sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
    }
}
