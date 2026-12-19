#include "D2Assert.h"
// Actual ACT1Q4_ResetInifussTree source: Iblis-Codex a1q4.cpp00592BD0 and93847 unpaired5E2F10.
// Callback adapter preserves the real two-formal status cycler declaration at the generic iterator boundary.
struct D2ActiveRoomStrc;
struct D2DynamicPathStrc{unsigned short offsetX,wPosX,offsetY,wPosY;};
struct D2StaticPathStrc{D2ActiveRoomStrc* room;int targetX,targetY,nXPos,nYPos;};
struct D2UnitStrc{int dwUnitType,cls;unsigned dwUnitId;char padC[0x2c];union{D2DynamicPathStrc* pDynamicPath;D2StaticPathStrc* pStaticPath;};char pad40[0x118];D2UnitStrc* pListNext;};
struct D2GameStrc{char pad[0x2230];D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];};
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned);
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*g,int type,unsigned id){D2_ASSERT(g);auto slot=sub_0000000140377260(type,g,id);if(!slot)return nullptr;for(auto u=*slot;u;u=u->pListNext)if(u->dwUnitId==id)return u;return nullptr;}
struct D2Act1Quest4Strc{char p0[0x30];unsigned nInifussTreeGUID;char p34[0x13];unsigned char bInifussTreeInitialized;char p48[0x10];int nInifussTreeObjectMode;};
struct D2QuestDataStrc{char p0[8];D2GameStrc*pGame;char p10[3];unsigned char nState;char p14[8];unsigned char nStatusFlags;char p1D[3];D2Act1Quest4Strc tQuestDataEx;};
using QUESTUNITITERATE=int(*)(D2GameStrc*,D2UnitStrc*,void*);
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs actual typed unit prefix shares the physical pointer ABI of canonical Unit aliases.
void QUESTS_StateDebug(D2QuestDataStrc*,int); // 0x0000000140367AF0
// iblis: differs actual typed quest prefix has the same pointer ABI as canonical quest aliases.
void SUNIT_IterateUnitsOfType(D2GameStrc*,int,void*,QUESTUNITITERATE); // 0x0000000140378CE0
// iblis: differs source-backed generic gameplay callback signature and typed game prefix have the same pointer ABI as legacy void-callback declarations.
int CallbackStatus(D2GameStrc*,D2UnitStrc*); // 0x0000000140423A70
int ACT1Q4_UnitIterate_UpdateQuestStateFlags(D2GameStrc*,D2UnitStrc*,void*); // 0x0000000140423AF0
// Actual Codex QUESTS.CPP1032 helper, also used by submitted426A40.
inline void QUESTS_UnitIterate(D2QuestDataStrc*q,int state,D2UnitStrc*u,QUESTUNITITERATE cb,bool iterate){q->nState=(unsigned char)state;if(iterate){D2_ASSERT(cb);SUNIT_IterateUnitsOfType(q->pGame,0,u,cb);}}
// 0x0000000140424DE0
void ACT1Q4_ResetInifussTree(D2QuestDataStrc*q){auto ex=&q->tQuestDataEx;if(ex->bInifussTreeInitialized==1){auto tree=SUNIT_GetServerUnit(q->pGame,2,ex->nInifussTreeGUID);if(tree&&tree->cls==30)UNITS_ChangeAnimMode(tree,0);q->nStatusFlags=0;QUESTS_UnitIterate(q,1,nullptr,reinterpret_cast<QUESTUNITITERATE>(CallbackStatus),true);QUESTS_StateDebug(q,3);ex->nInifussTreeObjectMode=0;SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,ACT1Q4_UnitIterate_UpdateQuestStateFlags);}else{q->nStatusFlags=0;QUESTS_UnitIterate(q,1,nullptr,reinterpret_cast<QUESTUNITITERATE>(CallbackStatus),true);QUESTS_StateDebug(q,3);ex->nInifussTreeObjectMode=0;}}
