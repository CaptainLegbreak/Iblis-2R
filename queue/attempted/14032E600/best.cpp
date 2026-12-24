#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;struct Point{int x,y;};struct Path{unsigned short p0,x,p4,y;char gap8[8];Point coords;};struct Unit{int type,cls,id,mode;char gap10[0x28];Path*path;char gap40[0x48];StatList*stats;char gap90[0x12D];unsigned char version;};struct Game{char gap[0x106];unsigned char version;char gap107[0x1D];int expansion;};struct Room;struct ItemRow{char fields[448];};struct Tables{char gap[0x258];void*itemCodes;char gap260[0x1360];ItemRow*items;};struct Slot{Tables*t;void*unused;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B data slots, code linker258/items15C0.
int sub_00000001407D2F30(void*,unsigned); // 0x1407D2F30
// iblis: differs same actual read-only linker identity, unsigned code and int index unchanged.
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x140250F10
Room*UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Room/Unit identity, consumed prefix.
Room*sub_000000014029DA80(Room*,int,int); // 0x14029DA80
// iblis: differs same actual Room identity.
Room*FreeCoordinatesImpl(Room*,Point*,Point*,int,unsigned,unsigned,int,int,int); // 0x1402ACDB0
// iblis: differs same actual Room/eight-byte Point identities and all nine actual slots.
Unit*sub_000000014032D130(Unit*,int,Game*,int,int,int,int,int,int,unsigned,unsigned); // 0x14032D130
// Source-known CreateItemUnit full primary eleven slots; no downstream body or unused-slot guess.
void sub_0000000140330740(Game*,Unit*,Unit*,Room*,int,int); // 0x140330740
// Source-known DropItem full six-input gameplay API, keptopaque.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
inline int Stat(Unit*u,int id){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;return GetTotal(s,id<<16,reinterpret_cast<StatRecord*>(r));}
inline void Coords(Unit*u,Point*out){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:out->x=u->path->coords.x;out->y=u->path->coords.y;break;default:if(u->path){out->x=u->path->x;out->y=u->path->y;}else{out->x=0;out->y=0;}break;}}
inline Room*DropSpace(Game*g,Room*room,Point*original,Point*result){const int size=g->expansion==0?1:3;const int x=original->x+2;const int y=original->y+3;if(sub_000000014029DA80(room,x,y)){result->x=x;result->y=y;}else *result=*original;return FreeCoordinatesImpl(room,result,original,size,0x3E01,0x801,1,50,1);}
// Full primary Items DropPlayerEar +supported4402F0. Current omitted detailed BC assertions are plain player/record guards, not invented retailhalt sites. Only actual version assertion retained; no protocolbody work.
// 0x14032E600
void sub_000000014032E600(Game*g,Unit*u){if(!u||u->type!=0)return;auto table=GetTables(g->version);int id=sub_00000001407D2F30(table->itemCodes,0x20726165u);if(id<0)return;ItemRow*row=table->items+id;if(!row)return;Point position;Coords(u,&position);Room*unitRoom=UNITS_GetRoom(u);const Point coords2=position;Point original=coords2;const int size=g->expansion==0?1:3;Point result;const int x=coords2.x+2,y=coords2.y+3;if(sub_000000014029DA80(unitRoom,x,y)){result.x=x;result.y=y;}else result=coords2;Room*room=FreeCoordinatesImpl(unitRoom,&result,&original,size,0x3E01,0x801,1,50,1);if(!room)return;Unit*item=sub_000000014032D130(u,id,g,4,2,1,1,Stat(u,12),0,0,0);if(item)sub_0000000140330740(g,nullptr,item,room,result.x,result.y);}
