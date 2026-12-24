// Positively identified through actual32-slot skill event table14164C5B0 and full primary SkillItem body. Ordinary offline gameplay; noncrypto seed.
struct Game{char pad[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Seed{unsigned low,high;};struct MonsterData{char pad[0x1A];unsigned char flags;};
struct Unit{int type,classId,id;char padC[4];MonsterData* data;char pad18[0x10];Seed seed;char pad30[0x58];StatList* stats;char pad90[0x9C];int context;char pad130[0x8D];unsigned char version;};
struct Damage{unsigned hit;unsigned short result;};
int EffectiveStat(Unit*,int,unsigned short); // 0x000000014020E7C0
inline unsigned Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
void Terror(Game*,Unit*,Unit*,int,int,int); // 0x00000001403BD1C0
// Primary Codex SkillItem.cpp458/005BFA10 Howl; actual full six-formal AIUTIL_ApplyTerrorCurseState declaration from AiUtil.cpp1884 retained, including unused skill/param slots.
// 0x000000014037B9E0
int sub_000000014037B9E0(Game* game,int event,Unit*attacker,Unit*unit,Damage*damage,unsigned packed,int level,int context){if(!attacker||!unit)return 0;if(unit->type!=1)return 0;if(unit->data&&(unit->data->flags&12))return 0;int chance=EffectiveStat(attacker,packed>>16,(unsigned short)packed);if(chance<=0)return 0;if((int)(Random(&attacker->seed)&127)>=chance)return 0;Terror(game,attacker,unit,130,20,20);return 1;}
