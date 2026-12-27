#include "D2Assert.h"
// non-original: __declspec(noalias) stands for what the link knew of the callees below, that they keep none of our pointers
struct Skill;struct Skills{char p[0x18];Skill* used;};struct Path{char p[0x34];int points;};
struct Unit{int type,cls;char p08[0x30];Path* path;char p40[0xC0];Skills* skills;char p108[0xB5];unsigned char version;};
struct Game{char p[0x106];unsigned char version;};
struct ModeChange{int mode;char p04[4];Unit* unit;char p10[0x19];unsigned char fail;};
struct MonRecord{char p[0x32];short base;};
struct Tables{char p[0xF60];int monsters;};struct Slot{Tables* data;void* unused;};extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs equivalent canonical16B data-table slot prefix, the monster count at 0xF60.
__declspec(noalias) MonRecord* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
// iblis: differs equivalent source-local monster record pointer prefix, baseID signedshort32.
__declspec(noalias) int sub_0000000140388F30(Unit*,int); // 0x0000000140388F30
__declspec(noalias) void PATH_CalculatePath(Path*,Unit*,int,int); // 0x0000000140224420
__declspec(noalias) void sub_000000014032D230(Game*,Unit*,int); // 0x000000014032D230
// iblis: differs equivalent source-local Game/Unit pointer views, actual matched three-slot mode ABI.
__declspec(noalias) int sub_0000000140366920(Game*,Unit*); // 0x0000000140366920
inline Path* DynamicPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline Skill* Used(Unit*u){D2_ASSERT(u);if(u->skills)return u->skills->used;return nullptr;}
inline int Base(Unit*u){if(u&&u->type==1){auto row=sub_00000001400670E0(u->version,u->cls);if(row)return row->base;return u->cls;}return -1;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data->monsters;}
// Actual supported modern wrapper105470 returns short; preserve its range validation before narrowing.
inline short ValidBase(unsigned char v,int id){if(id>=0&&id<Count(v))return(short)id;return -1;}
// Complete supported unpaired445F10 +primaryMonsterMode1386, including modern fail-if-skill-not-started flag29 and four-slot path calculation.
// 0x000000014038B5E0
int sub_000000014038B5E0(Game* game,ModeChange* change){auto unit=change->unit;
 if(sub_0000000140388F30(unit,change->mode)){auto path=DynamicPath(unit);if(!path->points){if(ValidBase(game->version,Base(unit))==110){PATH_CalculatePath(path,unit,0,1);sub_000000014032D230(game,unit,change->mode);return 1;}return 0;}PATH_CalculatePath(path,unit,0,1);}
 sub_000000014032D230(game,unit,change->mode);if(Used(unit)&&!sub_0000000140366920(game,unit)&&change->fail)return 0;return 1;
}
