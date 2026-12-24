#include "D2Assert.h"
// Actual ACT1Q4_ResetInifussTree source: Iblis-Codex a1q4.cpp00592BD0 and93847 unpaired5E2F10.
// Callback adapter preserves the real two-formal status cycler declaration at the generic iterator boundary.
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc{unsigned short offsetX,wPosX,offsetY,wPosY;};
struct D2StaticPathStrc{D2ActiveRoomStrc* room;int targetX,targetY,nXPos,nYPos;};
struct D2UnitStrc{int dwUnitType,cls;unsigned dwUnitId;char padC[0x2c];union{D2DynamicPathStrc* pDynamicPath;D2StaticPathStrc* pStaticPath;};char pad40[0x118];D2UnitStrc* pListNext;};
struct D2GameStrc{char pad[0x2230];D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];};
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int,D2GameStrc*,unsigned);
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}



// Real SUNIT_GetServerUnit object lookup, inlined by LTCG.
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*g,int type,unsigned id){D2_ASSERT(g);auto slot=sub_000000014032BC10(type,g,id);if(!slot)return nullptr;for(auto u=*slot;u;u=u->pListNext)if(u->dwUnitId==id)return u;return nullptr;}
struct D2Act1Quest4Strc{char p0[0x30];unsigned nInifussTreeGUID;char p34[0x13];unsigned char bInifussTreeInitialized;char p48[0x10];int nInifussTreeObjectMode;};
struct D2QuestDataStrc{char p0[8];D2GameStrc*pGame;char p10[3];unsigned char nState;char p14[8];unsigned char nStatusFlags;char p1D[3];D2Act1Quest4Strc tQuestDataEx;};
using QUESTUNITITERATE=int(*)(D2GameStrc*,D2UnitStrc*,void*);
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x0000000140238380
// iblis: differs actual typed unit prefix shares the physical pointer ABI of canonical Unit aliases.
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
// iblis: differs actual typed quest prefix has the same pointer ABI as canonical quest aliases.
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x000000014032D5F0
// iblis: differs source-backed generic gameplay callback signature and typed game prefix have the same pointer ABI as legacy void-callback declarations.
int CallbackStatus(D2GameStrc*,D2UnitStrc*); // 0x00000001403CB810
int ACT1Q4_UnitIterate_UpdateQuestStateFlags(D2GameStrc*,D2UnitStrc*,void*); // 0x00000001403CB890
// Actual Codex QUESTS.CPP1032 helper, also used by submitted426A40.
inline void QUESTS_UnitIterate(D2QuestDataStrc*q,int state,D2UnitStrc*u,QUESTUNITITERATE cb,bool iterate){q->nState=(unsigned char)state;if(iterate){D2_ASSERT(cb);SUNIT_IterateUnitsOfType(q->pGame,0,u,cb);}}
// 0x00000001403CCBD0
void ACT1Q4_ResetInifussTree(D2QuestDataStrc*q){auto ex=&q->tQuestDataEx;if(ex->bInifussTreeInitialized==1){auto tree=SUNIT_GetServerUnit(q->pGame,2,ex->nInifussTreeGUID);if(tree&&tree->cls==30)UNITS_ChangeAnimMode(tree,0);q->nStatusFlags=0;QUESTS_UnitIterate(q,1,nullptr,reinterpret_cast<QUESTUNITITERATE>(CallbackStatus),true);QUESTS_StateDebug_Inline(q,3);ex->nInifussTreeObjectMode=0;SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,ACT1Q4_UnitIterate_UpdateQuestStateFlags);}else{q->nStatusFlags=0;QUESTS_UnitIterate(q,1,nullptr,reinterpret_cast<QUESTUNITITERATE>(CallbackStatus),true);QUESTS_StateDebug_Inline(q,3);ex->nInifussTreeObjectMode=0;}}
