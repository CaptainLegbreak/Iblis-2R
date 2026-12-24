#include "D2Assert.h"
struct Skill;struct Skills{char p[0x18];Skill* used;};struct Path{char p[0x48];unsigned flags;char p4C[4];int type,previousType;char p58[0x48];int velocity,previousVelocity;char pA8[0x14];unsigned char distance;char pBD[7];int direction;};
struct Unit{int type,cls,id,mode;char p10[0x28];Path* path;char p40[0xC0];Skills* skills;char p108[0xB5];unsigned char version;};
struct Game{char p[0x106];unsigned char version;};
struct ModeChange{int mode;char p04[4];Unit* unit;char p10[0x19];unsigned char fail;};
struct Linked_140067150{char p[0xF0];unsigned char mode0,mode1,mode2,mode3;};
Linked_140067150* sub_0000000140067150(unsigned char,int); // 0x0000000140067150
struct MonRecord{char p[0x32];short base;};
struct Tables{char p[0xF98];int monsters;};struct Slot{Tables* data;void* unused;};extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs equivalent canonical16B data-table slot prefix, actual countF98.
MonRecord* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
// iblis: differs equivalent source-local monster record pointer prefix, baseID signedshort32.
void sub_0000000140224420(Path*,Unit*,int,int); // 0x0000000140224420
void sub_000000014032D230(Game*,Unit*,int); // 0x000000014032D230
// iblis: differs equivalent source-local Game/Unit pointer views, actual matched three-slot mode ABI.
inline Path* DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int Base(Unit*u){if(u&&u->type==1){const int id=u->cls;auto row=sub_00000001400670E0(u->version,id);if(row)return row->base;return id;}return -1;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->monsters;}
// Actual supported modern wrapper105470 returns short; preserve its range validation before narrowing.
inline short ValidBase(unsigned char v,int id){if(id>=0&&id<Count(v))return(short)id;return -1;}

inline int ClassId(Unit*u){if(u)return u->cls;return -1;}
// non-original scalar field view of the same four actualmode bytes; preserves generic byte-value/mask boundary, no extra reads or uses.
inline unsigned ModeByte(const Linked_140067150*r,int index){switch(index){case 0:return r->mode0;case 1:return r->mode1;case 2:return r->mode2;default:return r->mode3;}}
inline unsigned ModeFlag(unsigned char v,int id,int bit){auto record=sub_0000000140067150(v,id);if(record)return ModeByte(record,bit>>3)&(1u<<(bit&7));return 0;}
// Complete actual PATH_SetType primaryPath1896, constant type8 flags and direction from primary tables2110/2108.
inline void SetType8(Path*p){const unsigned flags=0x1E600;if(!(p->flags&0x4000))p->previousType=p->type;if(!(p->flags&0x10000))p->previousVelocity=p->velocity;p->type=8;p->flags=flags|(p->flags&0xFFF800FFu);p->direction=0;D2_ASSERT(p->previousType!=11);D2_ASSERT(p->previousType!=8);}
// Complete primary MonsterMode.cpp1738; modern version-aware tables and four-slot CalculatePath retained.
// 0x000000014038BA00
int sub_000000014038BA00(Game*game,ModeChange*change){auto unit=change->unit;
 if(!ModeFlag(game->version,ClassId(unit),3))return 0;if(!ModeFlag(game->version,ClassId(unit),13))return 0;
 if(unit&&unit->mode){auto path=DynamicPath(unit);SetType8(path);auto id=ValidBase(game->version,Base(unit));if(id!=78)path->distance=5;else path->distance=10;sub_0000000140224420(path,unit,0,1);sub_000000014032D230(game,unit,13);}return 1;
}
