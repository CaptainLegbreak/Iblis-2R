// Source-anchored ordinary quest/object initialization, current inline quest lookup.
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;char u10[0x114];unsigned flags;};
struct Game;struct Quest{int id;int unknown4;Game*game;char u10[0x300];Quest*prev;};
struct Control{Quest*last;};struct Game{char u0[0x170];unsigned frame;char u174[0x2064];Control*control;};
struct Seed{unsigned low,high;};
struct Init{Game*game;D2UnitStrc*object;D2ActiveRoomStrc*room;Seed*seed;char u20[8];int x,y;};
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs same established Unit liveprefix named D2UnitStrc; physicalpointer ABI unchanged.
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
inline unsigned Mode(D2UnitStrc*u){if(!u)return 0;return u->mode;}
struct Coord{int x,y;};
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// iblis: differs canonical matched definition establishes D2ActiveRoomStrc; older Room_1402AB0A0 declarations are equivalent physical prefixes.
unsigned short sub_00000001402AB0A0(D2ActiveRoomStrc*,int,int,int); // 0x00000001402AB0A0
// iblis: differs same ordinary Room_1402AB0A0 physicalprefix, D2ActiveRoomStrc canonical world-room identity.
D2UnitStrc* sub_000000014032C6B0(Game*,D2ActiveRoomStrc*,Coord*); // 0x000000014032C6B0
inline unsigned long long Roll(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
inline unsigned Limited(Seed*s,int max){if(max>0){if((max-1)&max)return (unsigned)Roll(s)%max;return (unsigned)Roll(s)&(max-1);}return 0;}
inline unsigned ItemsLimited(Seed*s,int max){return Limited(s,max);}
inline int ObjectsRange(Seed*s,int min,int max){return ItemsLimited(s,max-min)+min;}
// Ordinary noncryptographic game seed, actual full SEED/Items helper; no cryptographic use.
// 0x000000014036EBE0
void sub_000000014036EBE0(Init*op){
 if(Mode(op->object)!=0)return;sub_000000014027F320(op->object,2);
 // Non-original logical coordinate snapshot plus persistent real mutable output buffer. Both coordinates are published before collision query and gold drop.
 // Matched29DA80/2AB0A0 only read world collision/room data, so they cannot modify this coordinate buffer. Gold may mutate it; reload Y then X afterward.
 // Deferred POD buffer fields are fully initialized before any possible use or escape; no padding/extra accesses.
 Coord c;int x=op->x,y=op->y;int count=ObjectsRange(op->seed,1,10);
 for(int i=0;i<count;++i){int dx=Roll(op->seed)&3;int dy=Roll(op->seed)&3;auto room=COLLISION_GetRoomBySubTileCoordinates(op->room,x+dx,y+dy);
 if(room==op->room){x=op->x+dx;y=op->y+dy;c.x=x;c.y=y;if(!sub_00000001402AB0A0(room,x,y,0x3F11)){sub_000000014032C6B0(op->game,op->room,&c);y=c.y;x=c.x;}}
 }
}
