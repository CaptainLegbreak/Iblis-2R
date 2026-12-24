// Ported by tools/clone_port.py from the verified 0x000000014043A650 (sub_000000014043A650): the same code once relocations are masked.
#include "D2Assert.h"
#include <cstring>
struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct Record{char pad[0xfa];unsigned char usable;};struct ObjectData{Record* record;};struct D2UnitStrc{int type,classId,id,mode;ObjectData* data;unsigned char act;char pad[0x1f];Path* path;};
inline int GetX(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
int sub_00000001403BAF80(D2UnitStrc*,int,int); // 0x1403BAF80
// 0x0000000140473910
int sub_0000000140473910(D2UnitStrc* source,D2UnitStrc* target){D2_ASSERT(source);D2_ASSERT(target);// non-original: byte representation comparison retains the observed equality compare instruction orientation.
if(memcmp(&source->act,&target->act,1))return 0;int y=GetY(source);int x=GetX(source);return static_cast<unsigned>(sub_00000001403BAF80(target,x,y))<1020;}
