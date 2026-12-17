#include <algorithm>
struct D2GameStrc;struct AI42CDF0{char p0[0x28];unsigned char state;};struct Monster42CDF0{char p0[0x40];AI42CDF0* ai;};
struct D2UnitStrc{int type;char p4[0xC];Monster42CDF0* monster;char p18[0x20];void* path;};
int sub_000000014042CC10(D2GameStrc*,D2UnitStrc*,int,int,unsigned char,int,unsigned short); // 0x000000014042CC10
inline int Y(D2UnitStrc* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
inline int X(D2UnitStrc* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline AI42CDF0* GetAI(D2UnitStrc* unit){if(unit&&unit->type==1&&unit->monster)return unit->monster->ai;return 0;}
// Non-original minimal live unit/monster/path views; coordinate switch bodies follow actual Codex unit-kind2/4/5 selection.
// 0x000000014042CDF0
int sub_000000014042CDF0(D2GameStrc* game,D2UnitStrc* unit,D2UnitStrc* target,unsigned char state,int flag){if(!unit||!target)return 0;if(state>5){auto ai=GetAI(unit);ai->state=(unsigned char)std::min((unsigned)state,77U);}unsigned short flags=flag?4:0;int y=Y(target);int x=X(target);return sub_000000014042CC10(game,unit,x,y,state,1,flags);}


