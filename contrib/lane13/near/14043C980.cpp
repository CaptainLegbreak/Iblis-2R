// iblis: std:c++17
#include "D2Assert.h"
// 0x000000014043C980  Source/D2Game/Quests/a3q4.cpp
// Adapted from Iblis-Codex ACT3Q4_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a3q4.cpp) and D2MOO (MIT):
// the Golden Bird's messages: Cain (527, 531), Alkor (534 takes the golden bird, 538 hands out the potion of life)
// and Meshif (529 trades the jade figurine for the golden bird).
struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty; char gap105[0x20D3]; struct QuestControl* control;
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

struct D2Act3Quest4Strc
{
    char _unk0x00[0x1];
    unsigned char bWaitingForBoss;                   // +0x01
    unsigned char bBossAssigned;                     // +0x02
    char _unk0x03[0x5];
    unsigned char bTalkedToAlkor;                    // +0x08
    unsigned char bTalkedToCainOnce;                 // +0x09
    unsigned char bTalkedToCainTwice;                // +0x0A
    unsigned char bTalkedToMeshif;                   // +0x0B
    unsigned char bJadeFigurineDropPending;          // +0x0C
    char _unk0x0D[0x3];
    int nGoldenBirdsInGame;                          // +0x10
    unsigned char bJadeFigurineDropped;              // +0x14
    char _unk0x15[0x3];
    int nCurrentQuestFlag;                           // +0x18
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
    D2Act3Quest4Strc tAct3Quest4;                    // +0x20
    char _unk0x3C[0x1AC];
    D2QuestGUIDStrc tQuestPlayerGUIDs;               // +0x1E8
    char _unk0x26C[4];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
    char _unk0x2F4[0x14];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    bool bValue;
    bool bHasValue;
};

typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

struct D2BitBufferStrc{unsigned char* data;};
struct QuestControl{char gap[12];int valid;D2BitBufferStrc* flags;};
struct D2UnitStrc{int type;int cls;int id;int mode;D2PlayerDataStrc* player;char p18[0xC0];void* inventory;};
struct Owner_14030DF30;struct Unit_14030DF30;
void* sub_000000014030DF30(Owner_14030DF30*,Unit_14030DF30*); // 0x000000014030DF30
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x0000000140367AF0
void sub_000000014036B620(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x000000014036B620
void* GetPlayerData(D2UnitStrc*); // 0x000000014027D6D0
D2UnitStrc* FindItem(void*,unsigned,unsigned char); // 0x000000014032D450
void sub_0000000140366FF0(D2GameStrc*,D2UnitStrc*,unsigned,const D2OptionalBoolStrc&); // 0x0000000140366FF0
D2UnitStrc* sub_0000000140369690(D2GameStrc*,D2UnitStrc*,unsigned,int,int,int); // 0x0000000140369690
void ResetFlags(D2BitBufferStrc*,int); // 0x00000001402CA880
unsigned short PartyId(void*,D2UnitStrc*); // 0x000000014037E960
void PartyIterate(D2GameStrc*,unsigned short,PartyCallbackFunction,void*); // 0x000000014037E200
void PartyCallback(D2GameStrc*,D2UnitStrc*,void*); // 0x000000014043C8E0
void Deactivate(D2QuestDataStrc*,D2QuestArgStrc*); // 0x000000014043C690
struct D2ClientStrc;
void SendFlags(D2ClientStrc*,int,unsigned char,int,D2BitBufferStrc*); // 0x000000014035E2F0
// Existing known helper remains opaque; no packet construction or networking implementation is reproduced.
template<int State> inline bool Get(D2BitBufferStrc* p){D2_ASSERT(p);return(p->data[(320+State)/8]&(1<<((320+State)%8)))!=0;}
template<int State> inline void Set(D2BitBufferStrc* p){D2_ASSERT(p);p->data[(320+State)/8]|=1<<((320+State)%8);}
template<int State> inline void Clear(D2BitBufferStrc* p){D2_ASSERT(p);p->data[(320+State)/8]&=~(1<<((320+State)%8));}
inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* g,D2UnitStrc* p){return(D2BitBufferStrc*)sub_000000014030DF30((Owner_14030DF30*)g,(Unit_14030DF30*)p);}
inline D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* g,D2UnitStrc* p,unsigned tag){auto difficulty=g->nDifficulty;auto inv=GetPlayerData(p);return FindItem(inv,tag,difficulty);}
inline void ACT3Q4_UpdatePartyQuestState(D2GameStrc* g,D2UnitStrc* p){unsigned short id=0xFFFF;if(p&&p->inventory&&p->type==0)id=PartyId(p->inventory,p);if(id!=0xFFFF)PartyIterate(g,id,PartyCallback,nullptr);}
inline D2ClientStrc* GetClient(D2UnitStrc* p){if(!p||p->type!=0)return nullptr;return *(D2ClientStrc**)((char*)p->player+0xF0);}
inline void UpdateFlags(D2GameStrc* g,D2UnitStrc* p){auto f=PLAYER_GetQuestFlags(g,p);SendFlags(GetClient(p),0,6,0,f);}
inline unsigned int UNITS_GetUnitId(D2UnitStrc* p,const char*,int) { unsigned int nId = -1; if (p) nId = p->id; return nId; }
inline void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* list,int id){if(list->count>=32)return;for(int i=0;i<list->count;++i){if(list->nPlayerGUIDs[i]==id)return;}list->nPlayerGUIDs[list->count]=id;++list->count;}
inline void GlobalState(D2GameStrc* g){auto c=g->control;D2_ASSERT(c->valid);Set<13>(c->flags);}
// 0x000000014043C980
void ACT3Q4_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act3Quest4Strc* pQuestDataEx = &pQuestData->tAct3Quest4;
    const unsigned short nNpcId = pQuestArg->nNPCNo;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    D2BitBufferStrc* pQuestFlags = PLAYER_GetQuestFlags(pQuestArg->pGame, pQuestArg->pPlayer);
    if (Get<0>(pQuestFlags) == 1)
    {
        return;
    }

    if (nNpcId == 245)
    {
        if (nMessageIndex == 527)
        {
            Set<2>(pQuestFlags);
            if (pQuestData->fState == 1)
            {
                QUESTS_StateDebug(pQuestData,2);
                pQuestDataEx->bTalkedToCainOnce = 1;
                pQuestData->pfCallback[2] = Deactivate;
            }
            sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            pQuestDataEx->nCurrentQuestFlag = 2;
            ACT3Q4_UpdatePartyQuestState(pQuestArg->pGame, pQuestArg->pPlayer);
        }
        else if (nMessageIndex == 531)
        {
            Set<4>(pQuestFlags);
            pQuestDataEx->bTalkedToCainTwice = 1;
            sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
            pQuestDataEx->nCurrentQuestFlag = 4;
            ACT3Q4_UpdatePartyQuestState(pQuestArg->pGame,pQuestArg->pPlayer);
        }
    }
    else if (nNpcId == 254)
    {
        if (nMessageIndex == 534)
        {
            if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g')
                && !Get<1>(pQuestFlags)
                && !Get<0>(pQuestFlags))
            {
                sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g', D2OptionalBoolStrc());
                --pQuestDataEx->nGoldenBirdsInGame;
                if (pQuestData->bNotIntro && pQuestData->fState != 4)
                {
                    QUESTS_StateDebug(pQuestData,4);
                }

                Set<1>(pQuestFlags);
                pQuestDataEx->bTalkedToAlkor = 1;
                pQuestData->pfCallback[2] = Deactivate;
                pQuestDataEx->nCurrentQuestFlag = 1;
                ACT3Q4_UpdatePartyQuestState(pQuestArg->pGame,pQuestArg->pPlayer);
            }
        }
        else if (nMessageIndex == 538)
        {
            if (!Get<0>(pQuestFlags))
            {
                if (Get<1>(pQuestFlags))
                {
                    Clear<1>(pQuestFlags);
                    sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g', D2OptionalBoolStrc());
                    sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' 43j', D2OptionalBoolStrc());
                    Set<0>(pQuestFlags);
                    Set<13>(pQuestFlags);
                    ResetFlags(pQuestFlags,pQuestData->nQuestFilter);
                    Set<5>(pQuestFlags);
                    if (pQuestData->bNotIntro)
                    {
                        QUESTS_StateDebug(pQuestData,5);
                    }

                    sub_0000000140369690(pQuestArg->pGame, pQuestArg->pPlayer, ' zyx', 0, 2, 1);
                    UpdateFlags(pQuestArg->pGame,pQuestArg->pPlayer);
                    QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a3q4.cpp", 513));
                }

                if (Get<13>(pQuestFlags))
                {
                    GlobalState(pQuestArg->pGame);
                    pQuestData->pfSeqFilter(pQuestData);
                }
            }
        }
    }
    else if (nNpcId == 264)
    {
        if (nMessageIndex == 529)
        {
            if (ITEMS_FindQuestItem(pQuestArg->pGame, pQuestArg->pPlayer, ' 43j'))
            {
                pQuestData->pfCallback[2] = Deactivate;
                sub_0000000140366FF0(pQuestArg->pGame, pQuestArg->pPlayer, ' 43j', D2OptionalBoolStrc());
                --pQuestDataEx->nGoldenBirdsInGame;
                if (sub_0000000140369690(pQuestArg->pGame, pQuestArg->pPlayer, ' 43g', 0, 2, 1))
                {
                    ++pQuestDataEx->nGoldenBirdsInGame;
                    QUESTS_StateDebug(pQuestData,3);
                    pQuestDataEx->bTalkedToMeshif = 1;
                    pQuestData->pfCallback[2] = Deactivate;
                }
            }
        }
    }
}

