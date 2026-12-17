#include "D2Assert.h"
#include <string.h>
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
struct Path{unsigned short reserved0,x,reserved4,y;char gap8[8];int staticX,staticY;};struct Unit{unsigned type;char gap4[0x34];Path*path;};
void sub_00000001401B7640(Unit*,int*,int*); // 0x1401B7640
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?u->path->x:0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?u->path->y:0;}}
// non-original observed Unit prefix view for canonical076480 opaque Room-labelled result; declaration retains verified tree, caller proves type/path use.
// 0x1401B7730
int sub_00000001401B7730(Unit*u,int*outX,int*outY){auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(target){*outX=X(target);*outY=Y(target);}else{D2_ASSERT(u);D2_ASSERT(u->type!=5);auto path=u->path;unsigned short x;memcpy(&x,&path->staticX,2);*outX=x;unsigned short y;memcpy(&y,reinterpret_cast<const char*>(&path->staticX)+2,2);*outY=y;}if(!*outX||!*outY)sub_00000001401B7640(u,outX,outY);return 1;}
