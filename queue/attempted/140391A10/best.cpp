#include "D2Assert.h"
extern "C" void* memset(void*,int,unsigned long long);
struct Room;struct StatList;struct StatRecord;
struct Coord{int x,y;};
struct Path{unsigned short fx,x,fy,y;char u8[8];Coord position;char u18[8];Room*room;};
struct Unit{int type,classId,id;unsigned mode;char u10[0x18];unsigned low,high;char u30[8];Path*path;char u40[0x48];StatList*stats;char u90[0x94];unsigned flags;char u128[0x95];unsigned char version;};
struct Game{char u0[0x106];unsigned char version;char u107[0x1d];int expansion;unsigned short itemFormat;char u12A[0x42];int castId;};
struct Op{Game*game;Unit*object;Unit*player;};struct ShrineRecord{unsigned code,arg0,arg1;};
struct ItemDrop{Unit*unit;void*seed;Game*game;int itemLevel,unused1c,id,spawn,x,y;Room*room;unsigned short initFlags,itemFormat;int force,quality;char u44[0x20];int quantityOverride;char rest[0xc8-0x68];};
// Full200-byte initialized item-drop value is observed in both source-positive shrine builds; untouched remainder represents actual cleared item-description fields, not frame padding.
struct Missile{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char u44[0x24];int castId;char u6c[0x2c];};
struct Table;struct DataTables{char u0[0x258];Table*itemCodes;};struct DataSlot{DataTables*tables;void*other;};
extern DataSlot g_0000000141D259C0[]; // 0x0000000141D259C0
int Lookup(const Table*,unsigned); // 0x0000000140761FF0
StatRecord* GetRecord(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void SetStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
Room* FindRoom(Room*,int,int); // 0x0000000140255D60
Room* FreeCoords(Room*,Coord*,Coord*,int,unsigned,unsigned,int,int,int); // 0x0000000140265040
Unit* CreateItem(Game*,ItemDrop*,int); // 0x00000001402E2660
int ItemLevel(Unit*,int); // 0x00000001402E43E0
void Refresh(Unit*); // 0x0000000140262540
Unit* CreateMissile(Game*,Missile*); // 0x00000001403AEEA0
// iblis: differs all opaque gameplay pointer views are the same actual objects, with complete source-proven inputs; no private callee bodies or clobber assumptions.
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->position.x;}auto p=u->path;if(p)return p->x;return 0;}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->position.y;}auto p=u->path;if(p)return p->y;return 0;}
inline void Coords(Unit*u,Coord*c){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:*c=u->path->position;break;default:if(auto p=u->path){c->x=p->x;c->y=p->y;}else{c->x=0;c->y=0;}}}
// Actual static room is path+0, dynamic room+20; expose the shared source path appropriately.
inline Room* UnitRoom(Unit*u){switch(u->type){case 2:case 4:case 5:return *reinterpret_cast<Room**>(u->path);}auto p=u->path;return p?p->room:nullptr;}
inline unsigned long long Random(Unit*s){unsigned long long v=0x6ac690c5ull*s->low+s->high;s->high=(unsigned)(v>>32);s->low=(unsigned)v;return v;}
inline unsigned Limited(Unit*s,int max){if(max<=0)return 0;if((max-1)&max)return (unsigned)Random(s)%max;return (unsigned)Random(s)&(max-1);}
inline unsigned Roll(Unit*u,int max){D2_ASSERT(u);return Limited(u,max);}
inline int Value(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto rec=GetRecord(u->version,stat);if(!rec)return 0;return GetTotal(list,(stat<<16)+layer,rec);}
inline int ItemId(unsigned char v,unsigned code){D2_ASSERT(v>=1&&v<=3);return Lookup(g_0000000141D259C0[v].tables->itemCodes,code);}
// Actual ItemMode641 + Collisn1565 bodies, modern expansion size1/3 and fullnine arguments.
inline Room* FreeSpace(Game*g,Room*r,Coord*input,Coord*output){int x=input->x+2,y=input->y+3;int size=g->expansion?3:1;if(FindRoom(r,x,y)){output->x=x;output->y=y;}else *output=*input;return FreeCoords(r,output,input,size,0x3e01,0x801,1,50,1);}
inline unsigned NextContext(Game*g){if(!g)return ~0u;int n=g->castId;return g->castId=n==0x7ffffffe?1:n+1;}
// Complete primary ObjMode3674/3750, source-anchored shrine21/22, modern dataset first.
// 0x140391A10
void Shrine(unsigned char dataset,Op*op,ShrineRecord*record){
 int count=Roll(op->object,record->arg1-record->arg0)+record->arg0;
 for(int i=0;i<count;++i){int id=ItemId(op->game->version,0x206d7067);D2_ASSERT(id!=-1);Coord at;Coords(op->player,&at);Coord found;Room*room=FreeSpace(op->game,UnitRoom(op->player),&at,&found);if(room){ItemDrop drop;memset(&drop,0,sizeof(drop));drop.game=op->game;drop.itemFormat=op->game->itemFormat;drop.id=id;drop.spawn=3;drop.x=found.x;drop.y=found.y;drop.room=room;drop.initFlags=1;drop.quality=0;drop.itemLevel=ItemLevel(op->player,0);drop.quantityOverride=1;Unit*item=CreateItem(op->game,&drop,0);SetStat(item,70,1,0);Refresh(item);if(item)item->flags|=1;}}
 int offsetsX[]={-6,-6,0,0,6,6};int offsetsY[]={6,-6,6,-6,6,-6};unsigned context=NextContext(op->game);
 for(int i=0;i<6;++i){Missile m;memset(&m,0,sizeof(m));m.flags=1312;m.x=X(op->object);m.y=Y(op->object);m.targetX=m.x+offsetsX[i];m.targetY=m.y+offsetsY[i];m.owner=op->player;m.origin=op->object;m.gfx=1;m.missile=48;int level=Value(op->player,12,0)/5;if(level<1)level=1;else if(level>8)level=8;m.level=level;m.castId=context;CreateMissile(op->game,&m);}
}
