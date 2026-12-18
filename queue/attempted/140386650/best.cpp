#include "D2Assert.h"
// Adapted from Iblis-Codex ACT5Q1_Callback11_ScrollMessage (1.14d) and D2MOO's a5q1.cpp (MIT).
// iblis: std:c++17
struct D2UnitStrc {char beforeId[8];int id;};
struct D2BitBufferStrc {unsigned char* pBuffer;};
struct D2QuestGUIDStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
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

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];unsigned short count;
};

struct D2Act5Quest1Strc
{
    char _unk0x00[0x10];
    unsigned char bLarzukStartActivated;             // +0x10
    char _unk0x11[0xD];
    unsigned char bLarzukEndActivated;               // +0x1E
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x4];
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act5Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x3F[0x1A9];
    D2QuestGUIDStrc tLarzukPlayerGUIDs;              // +0x1E8
    char _unk0x26C[0x84];
    int nQuestFilter;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

extern unsigned masks[32]; // 0x000000014165ABB0
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc*,D2UnitStrc*); // 0x000000014030DF30
// iblis: differs equivalent owner+104/player prefix model; actual returned entry is the observed quest bitbuffer.
void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc*,int); // 0x00000001402CA880
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x0000000140378CE0
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x0000000140367AF0
void QUESTS_UnitIterate(D2QuestDataStrc*,int,D2UnitStrc*,QUESTUNITITERATE,bool); // 0x0000000140367870
void sub_000000014036B620(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x000000014036B620
int CallbackStart(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403865A0
int CallbackEnd(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403863E0
inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc*g,D2UnitStrc*u){return sub_000000014030DF30(g,u);}
inline int UNITS_GetUnitId(D2UnitStrc*u,const char*,int){return u?u->id:-1;}
// Actual QuestRecord operations; mask array and byte result preserve source bit semantics.
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc*b,int q,int n){D2_ASSERT(b);long long bit=q*16;bit+=n;return (b->pBuffer[bit>>3]&(unsigned char)masks[bit&7])!=0;}
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc*b,int q,int n){D2_ASSERT(b);long long bit=q*16;bit+=n;b->pBuffer[bit>>3]|=(unsigned char)masks[bit&7];}
// GUID list source matches verified428DC0's32-entry bounded uniqueness helper.
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc*g,int id){if(g->count>=32)return;for(int i=0;i<g->count;++i)if(g->nPlayerGUIDs[i]==id)return;g->nPlayerGUIDs[g->count++]=id;}

// 0x0000000140386650
void ACT5Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act5Quest1Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo != 0x1FF)
    {
        return;
    }

    D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer);
    if (nMessageIndex == 20077)
    {
        pQuestDataEx->bLarzukStartActivated = 1;
        QUESTS_StateDebug(pQuestData, 2);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, CallbackStart);
        sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 20090)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) != 1)
        {
            return;
        }

        pQuestDataEx->bLarzukEndActivated = 1;
        QUESTRECORD_ResetIntermediateStateFlags(pQuestFlags, pQuestData->nQuestFilter);
        QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter, 5);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13) && pQuestData->fState != 5)
        {
            QUESTS_StateDebug(pQuestData, 5);
            pQuestData->pfSeqFilter(pQuestData);
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 13, nullptr, CallbackEnd, 1);
        }

        QUESTS_AddPlayerGUID(&pQuestData->tLarzukPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a5q1.cpp", 242));
    }
}
