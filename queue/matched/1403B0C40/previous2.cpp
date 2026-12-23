#include "D2Assert.h"
struct Unit;struct Path{char gap[0x70];Unit*target;};struct Ai{char gap[0x60];void*game;int id,type;};struct Monster{char gap[0x38];Ai*ai;};struct Used{char gap[0x30];int target;};struct List{char gap[0x18];Used*used;};struct Unit{int type,classId,id;char gapc[4];Monster*g_aDataTables;char gap18[0x20];Path*path;char gap40[0xc0];List*skills;};struct Game{char gap[0x106];unsigned char version;};struct Pet{char gap[4];unsigned char flags;char rest[0xc3];};struct Tables{char gap[0x12f8];Pet*rows;unsigned long long count;};struct D2DataTablesSlotStrc{Tables*t;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs actual same16Bslots with full petvector pointer12F8/QWORDcount1300.
void Validate(Game*,Unit*); // 0x0000000140378760
// iblis: differs realordinary game/unit2formal validation.
struct D2UnitStrc;struct D2GameStrc;
D2UnitStrc* Lookup(D2GameStrc*,int,int); // 0x00000001403772D0
int PetType(Unit*,int); // 0x0000000140363C70
static __forceinline int Call_PetType(Unit* a0, int a1) { return PetType(a0, a1); }
inline Unit* Target(Game*g,Unit*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto p=u->path;auto t=p?p->target:nullptr;return t!=u?t:nullptr;}
inline Unit* Owner(Unit*u){if(!u||u->type!=1)return nullptr;auto a=u->g_aDataTables?u->g_aDataTables->ai:nullptr;if(!a||!a->game)return nullptr;return reinterpret_cast<Unit*>(Lookup(static_cast<D2GameStrc*>(a->game),a->type,a->id));}
inline Pet* PetRecord(unsigned char v,int id){D2_ASSERT(v>=1&&v<=3);if(id<0)return nullptr;auto t=g_aDataTables[v].t;if((unsigned long long)id>=t->count)return nullptr;return &t->rows[id];}
inline Used* UsedSkill(Unit*u){D2_ASSERT(u);if(!u->skills)return nullptr;return u->skills->used;}
// 0x00000001403B0C40
int SKILLS_SrvSt03_Unsummon(Game*g,Unit*u,int skill,int level){auto t=Target(g,u);if(!t||t->type!=1||u->type!=0||Owner(t)!=u)return 0;int type=Call_PetType(u,t->id);auto row=PetRecord(g->version,type);if(!row||!(row->flags&8))return 0;auto used=UsedSkill(u);if(!used)return 0;used->target=t->id;return 1;}
