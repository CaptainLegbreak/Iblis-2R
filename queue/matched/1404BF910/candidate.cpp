// Ported by tools/clone_port.py from the verified 0x0000000140485ED0 (sub_0000000140485ED0): the same code once relocations are masked.
#include "D2Assert.h"
#include <cstring>
struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct Record{char pad[0xfa];unsigned char usable;};struct ObjectData{Record* record;};struct D2UnitStrc{int type,classId,id,mode;ObjectData* data;unsigned char act;char pad[0x1f];Path* path;};
inline int GetX(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
int sub_0000000140413360(D2UnitStrc*,int,int); // 0x140413360
// 0x00000001404BF910
int sub_00000001404BF910(D2UnitStrc* source,D2UnitStrc* target){D2_ASSERT(source);D2_ASSERT(target);// non-original: byte representation comparison retains the observed equality compare instruction orientation.
if(memcmp(&source->act,&target->act,1))return 0;int y=GetY(source);int x=GetX(source);return static_cast<unsigned>(sub_0000000140413360(target,x,y))<1020;}
