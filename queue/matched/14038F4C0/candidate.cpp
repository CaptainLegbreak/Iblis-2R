// Source-anchored Ancients quest doors: complete modern546FE0/549CF0 +primarya5q5.cpp1306/1424.
#include "D2Assert.h"
struct Game;struct D2UnitStrc;struct D2ActiveRoomStrc;
struct D2UnitStrc{int type;unsigned cls;int id;unsigned mode;char u10[0xA2];unsigned short sound;char uB4[4];D2UnitStrc* soundUnit;char uC0[0x64];unsigned flags;};
struct Quest{int id;char u4[0xD];unsigned char notIntro;char u12[0xE];unsigned char defeated;char u21[0x47];unsigned char activated;char u69[0x17];int doorMode;char u84[0x26C];int filter;char u2F4[0x1C];Quest* prev;};
struct Control{Quest* last;};
struct Game{char u0[0x106];unsigned char version;char u107[0x69];unsigned frame;char u174[0x2064];Control* control;};
struct DrlgRoom{char u0[0x50];unsigned flags;};
struct D2ActiveRoomStrc{char u0[0x18];DrlgRoom* drlg;};
struct ObjectOperation{Game* game;D2UnitStrc* unit;D2UnitStrc* player;void* seed;int id;};
struct D2TxtRecord_000000014029C050{char u0[0x98];unsigned frames[8];char uB8[0xB0];};
struct BitBuffer{unsigned char* data;};
// Actual immutable Fog BitManip.cpp bitmask initializer, same source-known table.
const int g_dwBitMasks[32]={static_cast<int>(0x00000001u),static_cast<int>(0x00000002u),static_cast<int>(0x00000004u),static_cast<int>(0x00000008u),static_cast<int>(0x00000010u),static_cast<int>(0x00000020u),static_cast<int>(0x00000040u),static_cast<int>(0x00000080u),static_cast<int>(0x00000100u),static_cast<int>(0x00000200u),static_cast<int>(0x00000400u),static_cast<int>(0x00000800u),static_cast<int>(0x00001000u),static_cast<int>(0x00002000u),static_cast<int>(0x00004000u),static_cast<int>(0x00008000u),static_cast<int>(0x00010000u),static_cast<int>(0x00020000u),static_cast<int>(0x00040000u),static_cast<int>(0x00080000u),static_cast<int>(0x00100000u),static_cast<int>(0x00200000u),static_cast<int>(0x00400000u),static_cast<int>(0x00800000u),static_cast<int>(0x01000000u),static_cast<int>(0x02000000u),static_cast<int>(0x04000000u),static_cast<int>(0x08000000u),static_cast<int>(0x10000000u),static_cast<int>(0x20000000u),static_cast<int>(0x40000000u),static_cast<int>(0x80000000u)}; // 0x000000014165ABB0
// iblis: differs immutable const view of the actual .rdata mask table; canonical int view does not change stored bits.
BitBuffer* sub_000000014030DF30(Game*,D2UnitStrc*); // 0x000000014030DF30
// iblis: differs same proved Owner_14030DF30 game and Unit_14030DF30 prefixes; actual return BitBuffer entry, pointer ABI unchanged.
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_000000014027F320(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs same established Unit prefix, D2UnitStrc name only; pointer ABI unchanged.
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
void sub_0000000140336310(Game*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs D2UnitStrc is the canonical Unit liveprefix, same physical pointer ABI and full8formals.
void sub_00000001402AA2B0(D2UnitStrc*); // 0x00000001402AA2B0
void OBJECTS_VisitRoomTiles(ObjectOperation*); // 0x0000000140411E50
inline unsigned Mode(D2UnitStrc*u){if(!u)return 0;return u->mode;}
inline Quest* FindQuest(Game*g,int id){auto c=g->control;if(c)for(auto q=c->last;q;q=q->prev)if(q->id==id)return q;return nullptr;}
inline void Sound(D2UnitStrc*u,unsigned short id,D2UnitStrc*target){D2_ASSERT(u);u->sound=id;u->soundUnit=target;sub_00000001402AA2B0(u);u->flags|=0x400;}
inline void PortalFlag(D2ActiveRoomStrc*r,int reset){if(r){if(reset)r->drlg->flags&=~0x400000u;else r->drlg->flags|=0x400000;}}
inline int GetBit(unsigned char*bits,long long pos){const long long& posRef = pos;
return g_dwBitMasks[posRef&7]&bits[posRef>>3];}
inline int State(BitBuffer*b,int quest,int flag){D2_ASSERT(b);return GetBit(b->data,(long long)(quest<<4)+flag)!=0;}
struct RefusalSound{ObjectOperation*op;bool active;__forceinline ~RefusalSound(){if(active)Sound(op->player,20,op->player);}};
// 0x000000014038F4C0
int sub_000000014038F4C0(ObjectOperation*op){
 if(Mode(op->unit)!=0 && Mode(op->unit)!=2)return 0;
 RefusalSound sound={op,true};int result;auto q=FindQuest(op->game,35);auto flags=sub_000000014030DF30(op->game,op->player);
 if((State(flags,q->filter,0)||State(flags,q->filter,1)) && (!q->notIntro||q->defeated) && (!q->activated||q->defeated)){
 sound.active=false;auto r=sub_000000014029C050(op->game->version,op->id);
 if(Mode(op->unit)==0){sub_000000014027F320(op->unit,1);PortalFlag(UNITS_GetRoom(op->unit),0);sub_0000000140336310(op->game,op->unit,1,op->game->frame+(r->frames[1]>>8),nullptr,0,0,0);result=1;}
 else{OBJECTS_VisitRoomTiles(op);PortalFlag(UNITS_GetRoom(op->unit),1);return 1;}
 }else result=0;
 return result;
}
