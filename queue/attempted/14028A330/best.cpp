#include "D2Assert.h"
struct Unit_14027D6D0;
void*sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
struct Unit;struct ItemChain{char prefix[16];Unit*next;};
struct ItemData{char prefix[24];unsigned flags;char gap1c[0x38];unsigned char page,body;char gap56[0x4a];ItemChain chain;};
struct Path{char prefix[2];unsigned short x;char gap4[2];unsigned short y;char gap8[8];int staticX,staticY;};
struct Unit{unsigned type;int classId,id;unsigned mode;ItemData*item;char gap18[32];Path*path;};
struct Inventory{unsigned magic;char gap4[12];Unit*first;};
struct Record{unsigned mode,body;unsigned short x,y;unsigned page;Record(Unit*,unsigned);};
inline unsigned char Body(Unit*u){if(u->type==4&&u->item)return u->item->body;return 255;}
inline unsigned char Page(Unit*u){if(u->type==4&&u->item)return u->item->page;return 0;}
inline unsigned Hidden(Unit*u){if(u->type!=4)return 0;if(!u->item)return 0;return u->item->flags&16;}
// Actual assert-bearing dynamic getters from byte-verified Codex Path.cpp006488C0/00648900, also verified in2R42D400.
inline int PathX(Path*p){D2_ASSERT(p);return p->x;}
inline int PathY(Path*p){D2_ASSERT(p);return p->y;}
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?PathX(u->path):0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?PathY(u->path):0;}}
inline ItemChain* Chain(Unit*u){if(u->type==4&&u->item)return &u->item->chain;return nullptr;}
inline Record::Record(Unit*unit,unsigned currentMode){mode=currentMode;body=Body(unit);x=(unsigned short)X(unit);y=(unsigned short)Y(unit);page=Page(unit);}
// non-original: physical nullable output cursor address views defer dereference until the actual nonnull-output guards.
// 0x000000014028A330
int sub_000000014028A330(Unit_14027D6D0*self,unsigned char body,Record*records,int*ids,int count){const long long initial=count;auto inventory=static_cast<Inventory*>(sub_000000014027D6D0(self));if(inventory&&inventory->magic==0x1020304){auto unit=inventory->first;if(unit){auto recordCursor=reinterpret_cast<Record*>(reinterpret_cast<unsigned long long>(records)+initial*sizeof(Record));auto idCursor=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(ids)+initial*4);do{auto mode=unit->mode;if(!mode&&Body(unit)==body&&!Hidden(unit)){if(records){Record record(unit,mode);*recordCursor=record;}if(ids)*idCursor=unit->id;count=(int)((unsigned)count+1);recordCursor=reinterpret_cast<Record*>(reinterpret_cast<unsigned long long>(recordCursor)+16);idCursor=reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(idCursor)+4);}auto chain=Chain(unit);unit=chain?chain->next:nullptr;}while(unit);}}return count;}
