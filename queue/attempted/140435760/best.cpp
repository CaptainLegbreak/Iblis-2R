#include "D2Assert.h"
// Ported from D2R 93847 0x00000001405E8400 by tools/port93847.py (pair: shared callees, high). The 93847 comments below are kept.
// UNPAIRED markers (put this build's address there): 0x0000000140325990, 0x0000000140325C00, 0x0000000140325C50, 0x000000014034A330, 0x00000001405181C0, 0x0000000140518220, 0x0000000140518E80, 0x00000001405E8860
// INLINE? 0x0000000140325990 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325990.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140325C00 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325C00.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140325C50 has no pair here, and 93847 verified it: refs/d2r93847/inline/140325C50.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x000000014034A330 has no pair here, and 93847 verified it: refs/d2r93847/inline/14034A330.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x00000001405181C0 has no pair here, and 93847 verified it: refs/d2r93847/inline/1405181C0.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// INLINE? 0x0000000140518220 has no pair here, and 93847 verified it: refs/d2r93847/inline/140518220.cpp. If the original has no call where this one is called, LTCG inlined it: define it `inline` (no marker) with that body.
// 0x0000000140435760  Source/D2Game/Quests/a4q3.cpp
// Adapted from Iblis-Codex ACT4Q3_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a4q3.cpp) and D2MOO (MIT):
// Hell's Forge messages from Cain (246): 678 activates, 679 hands out the soulstone, 680 completes.
struct D2UnitStrc;
struct D2BitBufferStrc;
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
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act4Quest3Strc tQuestDataEx;                   // +0x20
    char _unk0x3D[0x1AB];
    D2QuestGUIDStrc tQuestPlayerGUIDs;               // +0x1E8
    char _unk0x26A[0x6];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct D2BitBufferStrc{unsigned char* data;};
struct Owner_14030DF30;struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30*,Unit_14030DF30*); // 0x000000014030DF30
extern unsigned g_000000014165ABB0[8]; // 0x000000014165ABB0
extern unsigned g_000000014165AC60[8]; // 0x000000014165AC60
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* p,int quest,int state){D2_ASSERT(p);long long bit=(int)(quest<<4);bit+=state;return (p->data[bit>>3]&g_000000014165ABB0[bit&7])!=0;}
inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* p,int quest,int state){D2_ASSERT(p);long long bit=(int)(quest<<4);bit+=state;p->data[bit>>3]|=g_000000014165ABB0[bit&7];}
inline void QUESTRECORD_ClearQuestState(D2BitBufferStrc* p,int quest,int state){D2_ASSERT(p);long long bit=(int)(quest<<4);bit+=state;p->data[bit>>3]&=g_000000014165AC60[bit&7];}
struct D2UnitStrc{int type;int cls;int id;};
inline int UNITS_GetUnitId(D2UnitStrc* unit,const char*,int){return unit?unit->id:-1;}
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x0000000140367AF0
void IteratePlayers(D2QuestDataStrc*,int,int,QUESTUNITITERATE,bool); // 0x0000000140367870
void sub_000000014036B620(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x000000014036B620
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* list,int id){int count=list->count;if(count>=32)return;for(int i=0;i<count;++i)if(list->nPlayerGUIDs[i]==id)return;list->nPlayerGUIDs[count]=id;++list->count;}
int Callback(D2GameStrc*,D2UnitStrc*,void*); // 0x0000000140434D50
D2UnitStrc* sub_0000000140369690(D2GameStrc*,D2UnitStrc*,unsigned,int,int,int); // 0x0000000140369690
struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    bool bValue;
    bool bHasValue;
};

void sub_0000000140366FF0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140366FF0

// 0x0000000140435760
void ACT4Q3_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nNPCNo = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    D2GameStrc* pGame = pQuestArg->pGame;
    D2BitBufferStrc* pQuestFlags = (D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)pGame,(Unit_14030DF30*)pPlayer);
    D2Act4Quest3Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (nNPCNo == 246)
    {
        if (nMessageIndex == 678)
        {
            pQuestDataEx->bCainActivated = 1;
            QUESTS_StateDebug(pQuestData,2);
            sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 679)
        {
            if (sub_0000000140369690(pQuestArg->pGame, pQuestArg->pPlayer, ' ssm', 0, 2, 0))
            {
                pQuestDataEx->bCainActivated = 1;
                if (pQuestData->fState < 2)
                {
                    QUESTS_StateDebug(pQuestData,2);
                }

                pQuestDataEx->bSoulstoneAcquired = 1;
                sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
        else if (nMessageIndex == 680)
        {
            if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1))
            {
                if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13) && pQuestData->fState != 5)
                {
                    pQuestData->nStatusFlags = 0;
                    IteratePlayers(pQuestData,13,0,Callback,false);
                    QUESTS_StateDebug(pQuestData,5);
                    pQuestData->pfSeqFilter(pQuestData);
                }

                sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' hfh', D2OptionalBoolStrc());
                sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' ssm', D2OptionalBoolStrc());
                QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0);
                QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuestFilter, 1);
                QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a4q3.cpp", 416));
                sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            }
        }
    }
}
