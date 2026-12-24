// Source-anchored object Init69 NihlathakOutsideTown, full verified93847 unpaired548FD0 and primarya5q3.cpp887.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;};
struct Quest{int id;char u4[0xA4];int leftTown;char uAC[6];unsigned char spawned;char uB3[0xD];int guid;char uC4[0x24C];Quest*prev;};
struct Control{Quest*last;};
struct Game{char u0[0x106];unsigned char version;char u107[0x20D1];Control*control;};
struct Init{Game*game;D2UnitStrc*object;D2ActiveRoomStrc*room;char u18[0x10];int x,y;};
struct Tables{char u0[0xF60];int nMonStats;char uF9C[0x1AC];unsigned short nNihlathak;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
D2UnitStrc* sub_00000001403154C0(Game*,D2ActiveRoomStrc*,int,int,int,int,short); // 0x00000001403154C0
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
inline Tables* DataTables(unsigned char version){D2_ASSERT(version>=1 && version<=3);return g_aDataTables[version].tables;}
// Actual MonsterTbls.cpp3166 MapSuperUniqueId mode2 adds the dataset MonStats count.
inline int MonsterId(unsigned char version){auto t=DataTables(version);return t->nNihlathak+t->nMonStats;}
// 0x00000001403402A0
void sub_00000001403402A0(Init*op){
 auto q=FindQuest(op->game,33);if(!q)return;
 if(q->leftTown!=1 || q->spawned)return;
 int id=MonsterId(op->game->version);
 auto monster=sub_00000001403154C0(op->game,op->room,id,op->x,op->y,1,0);
 if(monster){q->guid=monster->id;q->spawned=1;}
}
