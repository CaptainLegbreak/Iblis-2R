// Complete primary Common/SKILLS/Skills.cpp2860; modern flag forwarded unchanged.
#include "D2Assert.h"
using U64=unsigned long long;
struct SkillRecord{short id;char gap2[0xB2];short passiveState;};
struct Skill{SkillRecord*record;Skill*next;char gap10[0x28];int level;char gap3c[8];int owner;char gap48[4];int flags;};
struct Skills{Skill*first;};
struct Unit{char gap0[0x100];Skills*skills;char gap108[0xB5];unsigned char version;};
struct Tables{char gap0[0x11E8];char*skillRows;U64 skillCount;char gap11f8[0x48];short*passives;U64 passiveCount;};
struct Slot{Tables*table;void*unused;};
extern Slot g_0000000141E14C40[]; // 0x141E14C40
int sub_000000014029D380(Unit*,int); // 0x14029D380
void sub_000000014028F470(Unit*,int,unsigned char); // 0x14028F470
inline Slot* GetSlot(Unit*u){D2_ASSERT(u&&u->version>=1&&u->version<=3);return &g_0000000141E14C40[u->version];}
inline unsigned short PassiveId(Tables*t,unsigned i){if(i<t->passiveCount)return t->passives[i];return -1;}
inline SkillRecord* Record(Tables*t,int id){if(id<0||U64(id)>=t->skillCount)return nullptr;return reinterpret_cast<SkillRecord*>(t->skillRows+U64(id)*0x2EC);}
// Real HighestLevelSkill decisions expressed as nested source branches.
inline Skill* Highest(Unit*u,int id){if(!u->skills)return nullptr;auto s=u->skills->first;if(!s)return nullptr;Skill*best=nullptr;do{if(s->record->id==id&&!s->flags){if(!best)best=s;else if(s->owner==-1)best=s;else if(best->owner!=-1&&s->level>best->level)best=s;}s=s->next;}while(s);return best;}
// 0x14028F7C0
void SKILLS_RefreshPassiveSkills(Unit*u,unsigned char flag){auto slot=GetSlot(u);long long count=(int)slot->table->passiveCount;for(long long i=0;i<count;++i){auto current=slot->table;int id=(short)PassiveId(current,(unsigned)i);auto row=Record(current,id);if(row){short state=row->passiveState;if(state>0&&Highest(u,id)&&sub_000000014029D380(u,state))sub_000000014028F470(u,id,flag);}}}
