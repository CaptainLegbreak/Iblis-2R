#include "D2Assert.h"
// Complete ObjMode.cpp2697 chest algorithm and original Items1883/Units846/
// SUnit1399/2338 helpers. Current local mode scheduling and field values labelled.
struct Game;struct Unit;struct Target_14035EB80;
struct Data{unsigned quality;char p4[4];unsigned char interact;char p9[0xE7];Target_14035EB80*client;};
struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char p8[8];Point coords;};
struct Unit{int dwUnitType,dwClassId,dwUnitId,dwAnimMode;Data*data;char p18[0x20];Path*path;char p40[0x72];unsigned short token;char pB4[4];Unit*related;char pC0[8];unsigned char sparkle;char pC9[0x4F];unsigned dwDropItemCode;char p11C[8];unsigned flags;};
struct Seed{unsigned low,high;};struct Region{Seed pSeed;};
struct Game{char p0[0x106];unsigned char version;char p107[0x69];unsigned frame;};
struct Record{char p0[0x9C];unsigned frames1;char pA0[0x5F];unsigned char mode1;char p100[0x68];};
struct Op{Game*pGame;Unit*hObject,*hPlayer;Region*pObjectregion;int nObjectIdx;};
Record*GetObject(unsigned char,unsigned); // 0x000000014029C050
unsigned char Interact(Unit*); // 0x000000014027D9A0
int D2GAME_DoKeyCheck(Game*,Unit*); // 0x000000014031D990
int UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
void Refresh(Unit*); // 0x00000001402AA2B0
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
Unit*Drop(Op*,int); // 0x00000001403EECE0
Unit*DropCode(Game*,Unit*,unsigned,int); // 0x00000001403EEA60
struct ItemDrop;
Unit*DropItem(Game*,Unit*,int,int*,ItemDrop*,int,int); // 0x000000014032CE10
void Trap(Op*,unsigned char); // 0x00000001403E7510
// Unchanged known ordinary notification API; sender implementation stays opaque.
void UpdateUnit(Unit*,Target_14035EB80*); // 0x00000001403BA8E0
__forceinline int Mode(Unit*u){if(!u)return 0;return u->dwAnimMode;}
__forceinline void Sound(Unit*u,int sound,Unit*other){D2_ASSERT(u);u->related=other;u->token=(unsigned short)sound;Refresh(u);u->flags|=0x400;}
__forceinline Target_14035EB80*Client(Unit*u){if(!u||u->dwUnitType!=0)return nullptr;return u->data->client;}
__forceinline void Coords(Unit*u,Point*out){D2_ASSERT(u);switch(u->dwUnitType){case 2:case 4:case 5:*out=u->path->coords;break;default:if(u->path){out->x=u->path->x;out->y=u->path->y;}else{out->x=0;out->y=0;}break;}}
__forceinline unsigned char Sparkly(Unit*u){D2_ASSERT(u);return u->sparkle;}
__forceinline int IsMagic(Unit*u){int type=u?u->dwUnitType:6;if(type==4&&u->data)return u->data->quality>=4&&u->data->quality<=9;return 0;}
__forceinline unsigned Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
// Source callback retains second operation input even though this modern body
// consumes only its context. All external packet/event implementations opaque.
// 0x00000001403E79C0
int OBJECTS_OperateFunction04_Chest(Op*pOp,int operate){
 if(Mode(pOp->hObject)!=0)return 0;
 auto pRecord=GetObject(pOp->pGame->version,pOp->nObjectIdx);
 if(Interact(pOp->hObject)&0x80){int open=1;if(!pOp->hPlayer||pOp->hPlayer->dwClassId!=6)open=D2GAME_DoKeyCheck(pOp->pGame,pOp->hPlayer);if(!open){Sound(pOp->hPlayer,23,pOp->hPlayer);return 1;}}
 // Actual current mode/event publication precedes opaque notification/drop calls.
 if(pRecord->mode1){UNITS_ChangeAnimMode(pOp->hObject,1);Event(pOp->pGame,pOp->hObject,1,pOp->pGame->frame+1+(pRecord->frames1>>8),nullptr,0,0,0);}else UNITS_ChangeAnimMode(pOp->hObject,2);
 if(Interact(pOp->hObject)&0x80){Sound(pOp->hPlayer,11,pOp->hPlayer);UpdateUnit(pOp->hPlayer,Client(pOp->hPlayer));}
 unsigned nDropCount=(unsigned(Interact(pOp->hObject))>>7)+1;
 Point coords;Coords(pOp->hObject,&coords);
int nItemCount = 0;
    int nQuality;
    if (Sparkly(pOp->hObject) & 1) {
        nQuality = (int)(Random(&pOp->pObjectregion->pSeed) % 100) < 5 ? 6 : 4;
        nItemCount = 1;
    } else nQuality = 0;
    if (pOp->hObject && pOp->hObject->dwClassId == 397) {
        nQuality = 0;
        nItemCount = 0;
        const int nRoll = Random(&pOp->pObjectregion->pSeed) % 10000;
        if (nRoll < 200) {
            Unit* pItem = Drop(pOp, 7);
            if (!pItem) goto Default;
            {
                if (IsMagic(pItem)) goto Finish;
                pItem = Drop(pOp, 7);
                if (pItem && IsMagic(pItem)) goto Finish;
            }
        } else if (nRoll < 600) {
            Unit* pItem = Drop(pOp, 5);
            if (!pItem) goto Default;
            {
                if (IsMagic(pItem)) goto Finish;
                pItem = Drop(pOp, 5);
                if (pItem && IsMagic(pItem)) goto Finish;
            }
        } else if (nRoll < 1200) {
            Unit* pItem = Drop(pOp, 6);
            if (!pItem) goto Default;
            {
                if (IsMagic(pItem)) goto Finish;
                pItem = Drop(pOp, 6);
                if (pItem && IsMagic(pItem)) goto Finish;
            }
        } else if (nRoll < 3200) {
            for (int i = 0; i < 10; ++i) {
                Unit* pItem = Drop(pOp, 4);
                if (pItem) {
                    if (IsMagic(pItem)) ++nQuality;
                    ++nItemCount;
                }
                if (nQuality >= 3) break;
            }
            if (!nItemCount) goto Default;
            goto Finish;
        } else if (nRoll < 6200) {
            for (int i = 0; i < 10; ++i) {
                Unit* pItem = Drop(pOp, 4);
                if (pItem) {
                    if (IsMagic(pItem)) ++nQuality;
                    else ++nItemCount;
                }
                if (nQuality >= 2) break;
            }
            if (!nItemCount) {
                if (Drop(pOp, 0)) nItemCount = 1;
            } else if (nItemCount >= 7) goto Finish;
            for (int i = 0; i < 7 - nItemCount; ++i)
                DropCode(pOp->pGame, pOp->hObject, 0x20646C67, 0);
            goto Finish;
        }
    Default:
        for (int i = 0; i < 10; ++i) {
            Unit* pItem = Drop(pOp, 4);
            if (pItem) {
                if (IsMagic(pItem)) break;
                ++nItemCount;
            }
        }
        if (nItemCount < 4) {
            for (int i = 0; i < 4 - nItemCount; ++i) Drop(pOp, 0);
        }
        for (int i = 0; i < 5; ++i) DropCode(pOp->pGame, pOp->hObject, 0x20646C67, 0);
        for (int i = 0; i < 2; ++i) DropCode(pOp->pGame, pOp->hObject, 0x20337068, 0);
        for (int i = 0; i < 2; ++i) DropCode(pOp->pGame, pOp->hObject, 0x2033706D, 0);
    } else if ((int)(Random(&pOp->pObjectregion->pSeed) % 100) >= 25 || nItemCount || Interact(pOp->hObject) & 0x80) {
        unsigned int nSuccess = 0;
        for (unsigned int i = 0; i < nDropCount; ++i) {
            Unit* pItem = Drop(pOp, nQuality);
            if (pItem && IsMagic(pItem)) ++nSuccess;
        }
        if (nItemCount && !nSuccess) {
            for (unsigned int i = 0; i < 10; ++i) {
                Unit* pItem = Drop(pOp, nQuality);
                if (pItem && IsMagic(pItem)) break;
            }
        }
    }

Finish:
 D2_ASSERT(pOp->hObject);
 if(pOp->hObject->dwDropItemCode){int itemLevel;DropItem(pOp->pGame,pOp->hObject,2,&itemLevel,nullptr,-1,1);}
 D2_ASSERT(pOp->hObject);D2_ASSERT(pOp->hObject->dwUnitType==2);
 Trap(pOp,Interact(pOp->hObject)&0x7F);
 D2_ASSERT(Mode(pOp->hObject)!=0);
 return 1;
}
