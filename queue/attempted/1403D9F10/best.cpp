// iblis: std:c++17
#include "D2Assert.h"
struct D2UnitStrc;
struct D2GameStrc{char before[0x106];unsigned char version;};
struct Path{unsigned short unused,x,unused4,y;char gap08[8];unsigned short firstX,firstY;char gap14[0x5C];D2UnitStrc*target;};
struct StaticPath{char before[0x10];int x,y;};
struct MissileData{char before[0xC];short skill,level;};
// Non-original16-bit physical typeflag/adjacent-byte view: bit80 updates preserve every other bit, same two valid bytes. Current native uses OR/AND WORD1A.
struct Bits{unsigned short b0:7,b7:1,b8:8;};struct Monster{char before[0x1A];union{unsigned short flagPair;Bits bits;};};
struct D2UnitStrc{int type,classId,id,mode;union{Monster*monster;MissileData*missile;};char gap18[0x20];union{Path*path;StaticPath*staticPath;};char gap40[0xA8];int ownerType,ownerId;char gapF0[0x34];unsigned flags,flagsEx,context;};
struct Record_1400DD730{char before[0x25];unsigned char flagHigh;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs actual missile-record flagbyte25 physicalprefix; same canonicalrecord object, no helperbody claim.
D2UnitStrc*sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
void sub_0000000140378760(D2GameStrc*,D2UnitStrc*); // 0x0000000140378760
D2UnitStrc*sub_00000001403AF750(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x00000001403AF750
__forceinline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->level;}return 0;}
inline Path*DynamicPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline D2UnitStrc*Target(D2GameStrc*g,D2UnitStrc*u){sub_0000000140378760(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;if(!p)return nullptr;auto word=(unsigned long long)p->target;return (D2UnitStrc*)(word!=(unsigned long long)u?word:0);}
// Labelled Win64 identity view of actual target/self pointer equality, no tag assumptions.
inline int Flag(D2UnitStrc*u,unsigned){if(u&&u->type==1&&u->monster)return u->monster->bits.b7;return 0;}
inline void SetFlag(D2UnitStrc*u,unsigned short bit){if(u->type==1&&u->monster)u->monster->flagPair|=bit;}
inline void ClearFlag(D2UnitStrc*u,unsigned short bit){if(u->type==1&&u->monster)u->monster->flagPair&=~bit;}
// Complete primaryMonsterUnique2579 +validated UMOD29/5.
// 0x00000001403D9F10
void sub_00000001403D9F10(D2GameStrc*g,D2UnitStrc*m,int unused,int active){
 if(!active||!m||m->type!=3)return;
 int missile=m->classId;D2UnitStrc*owner=nullptr;if(m->flagsEx&0x400)owner=sub_00000001403772D0(g,m->ownerType,m->ownerId);if(!owner)return;
 auto record=sub_00000001400DD730(g->version,missile);if(!record||(record->flagHigh&0x10))return;if(Flag(owner,0x80))return;
 auto path=DynamicPath(m);auto target=Target(g,owner);int x,y;if(!target){x=path->firstX;y=path->firstY;}else{x=GetX(target);y=GetY(target);}
 int dx=GetX(owner)-x,dy=GetY(owner)-y;if(dx<0)dx=-1;else if(dx>0)dx=1;if(dy<0)dy=-1;else if(dy>0)dy=1;
 if(missile>=0x3F&&missile<=0x42){dx=0;dy=0;}SetFlag(owner,0x80);
 sub_00000001403AF750(g,missile,owner,Skill(m),Level(m),m->context,0,0,x-dy,y+dx,0);
 sub_00000001403AF750(g,missile,owner,Skill(m),Level(m),m->context,0,0,x+dy,y-dx,0);
 ClearFlag(owner,0x80);
}
