#include "D2Assert.h"
// Actual ACT1Q4_OpenPortalToTristram source: Iblis-Codex a1q4.cpp,00592D50.
// Retail entry receives the already selected quest extension directly.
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


// Real inline server-unit lookup and unit-coordinate accessors, Codex SUNIT/Clients.
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc*g,int type,unsigned id){D2_ASSERT(g);auto slot=sub_0000000140377260(type,g,id);if(!slot)return nullptr;auto u=*slot;while(u){if(u->dwUnitId==id)return u;u=u->pListNext;}return nullptr;}
inline int CLIENTS_GetUnitX(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nXPos;}return u->pDynamicPath?u->pDynamicPath->wPosX:0;}
inline int CLIENTS_GetUnitY(D2UnitStrc*u){switch(u->dwUnitType){case 2:case 4:case 5:return u->pStaticPath->nYPos;}return u->pDynamicPath?u->pDynamicPath->wPosY:0;}
// Non-original coordinate value boundary, with no added storage or uses.
struct PortalPosition{int y,x;PortalPosition(D2UnitStrc*u):y(CLIENTS_GetUnitY(u)+4),x(CLIENTS_GetUnitX(u)+4){}};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// Complete ten-formal gameplay declaration from93847 140432CE0.cpp; caller roles independently agree.
int CreatePortal(D2GameStrc*,D2UnitStrc*,D2ActiveRoomStrc*,int,int,int,D2UnitStrc**,int,int,int); // 0x00000001403B4430
struct D2Act1Quest4Strc{char pad[0x60];unsigned nCairnStoneAlphaGUID;unsigned char bOpenPortalTimerActive,bPortalToTristramOpened;};
// 0x0000000140425460
bool sub_0000000140425460(D2GameStrc*pGame,D2Act1Quest4Strc*pQuestDataEx){
 auto pCairnStone=SUNIT_GetServerUnit(pGame,2,pQuestDataEx->nCairnStoneAlphaGUID);
 // Non-original explicit coordinate snapshots preserve the observed getter evaluation phase.
 if(pCairnStone){PortalPosition position(pCairnStone);if(CreatePortal(pGame,nullptr,UNITS_GetRoom(pCairnStone),position.x,position.y,38,nullptr,60,1,0)){
 pQuestDataEx->bPortalToTristramOpened=1;pQuestDataEx->bOpenPortalTimerActive=0;return true;}return false;}
 pQuestDataEx->bOpenPortalTimerActive=0;return true;}
