// Complete PlrSkills268 ApplyStateMonster, UnitMode703 setter and Path1875 direction hierarchy.
#include "D2Assert.h"
struct PointU{unsigned x,y;};struct PointI{int x,y;};
struct Path{PointU precision;char p8[0x78];float direction,newDirection;};
struct StaticPath{char p0[0x10];int x,y;};
struct Unit{int type,cls,id,mode;char p10[0x28];union{Path*path;StaticPath*staticPath;};char p40[0xE4];unsigned flags;char p128[0x95];unsigned char version;};
struct StatList;struct Record_1400DD5D0;struct StatRecord;
StatList* sub_000000014020EC20(Unit*,int); // 0x14020EC20
// iblis: differs same actual Unit pointer and StatsEx state-list identity, private prefix names only; two inputs retained.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x14020BB00
void sub_00000001400B77E0(Unit*,unsigned short); // 0x1400B77E0
// Complete Monster942 ChangeMonsterClass role; modern observed unsigned16 class input, remaining API opaque.
int sub_000000014006C1A0(Unit*,int); // 0x14006C1A0
void sub_00000001400CB3B0(Unit*); // 0x1400CB3B0
// iblis: differs neither call here sets the second argument, so it is left out
void sub_00000001400B6300(Unit*,int); // 0x1400B6300
void sub_000000014011DF10(Unit*,int,int); // 0x14011DF10
void sub_0000000140244D00(PointU,PointU,PointI*,unsigned*); // 0x140244D00
// iblis: differs names of same source-proven two packed8B points and two output pointers; canonical fullfour slots retained.
inline int Value(unsigned char v,StatList*list,int stat){auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;if(!list)return 0;return BaseStat(list,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline void SetMode(Unit*u,int mode){if(u)u->flags&=~0x40u;if(sub_000000014006C1A0(u,mode)){sub_00000001400CB3B0(u);sub_00000001400B6300(u,mode);sub_000000014011DF10(u,mode,0);}}
inline Path* Dynamic(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return reinterpret_cast<unsigned short*>(u->path)[1];return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return reinterpret_cast<unsigned short*>(u->path)[3];return 0;}}
inline void Direction(Path*p,int x,int y,int both){if(p){PointU target{static_cast<unsigned>((x<<16)+0x8000),static_cast<unsigned>((y<<16)+0x8000)};PointI step;unsigned direction;sub_0000000140244D00(p->precision,target,&step,&direction);if(both){const unsigned masked=static_cast<unsigned char>(direction)&63u;float value=float(masked);p->direction=value;p->newDirection=value;}}}
// 0x140189E60
void sub_0000000140189E60(Unit*u,int state){int type=u?u->type:6;if(type!=1)return;auto list=sub_000000014020EC20(u,state);if(!list)return;int value=Value(u->version,list,355);int mode=u->mode;sub_00000001400B77E0(u,static_cast<unsigned short>(value));if(mode==8)SetMode(u,8);else SetMode(u,1);if(value==0x21F){Path*p=Dynamic(u);int y=Y(u)+10;int x=X(u);Direction(p,x,y,1);}}

