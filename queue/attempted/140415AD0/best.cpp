#include "D2Assert.h"
// Non-original minimal unit/path prefixes; generic coordinates follow actual Units/PATH source shapes.
struct Unit{unsigned type;char pad[0x34];void* path;};
bool sub_000000014037ABB0(Unit*); // 0x000000014037ABB0
inline int X(Unit* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(Unit* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
// 0x0000000140415AD0
void sub_0000000140415AD0(Unit* unit,int* x,int* y){if(unit->type>1){*x=0;*y=0;return;}if(sub_000000014037ABB0(unit)){D2_ASSERT(unit->type!=5);auto path=unit->path;*x=*(unsigned short*)((char*)path+0x18);*y=*(unsigned short*)((char*)path+0x1a);}else{*x=X(unit);*y=Y(unit);}}
