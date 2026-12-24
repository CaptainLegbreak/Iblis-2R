// Positively identified through actual32-slot skill event table14164C5B0 and full primary SkillItem body. Ordinary offline gameplay; noncrypto seed.
struct Game{char pad[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Seed{unsigned low,high;};struct MonsterData{char pad[0x1A];unsigned char flags;};
struct Unit{int type,classId,id;char padC[4];MonsterData* data;char pad18[0x10];Seed seed;char pad30[0x58];StatList* stats;char pad90[0x9C];int context;char pad130[0x8D];unsigned char version;};
struct Damage{unsigned hit;unsigned short result;};
int EffectiveStat(Unit*,int,unsigned short); // 0x000000014020E7C0
inline unsigned Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
struct Linked_140067150{char pad[5];unsigned char flags;};
Linked_140067150* MonsterRecord(unsigned char,int); // 0x0000000140067150
// Primary Codex SkillItem.cpp1130/005BF960 Knockback; current generic event ABI retains game/event prefix ignored by legacy stdcall form. Linked monster flags5 large8/small4 are actual current source-adapted fields.
// 0x000000014037B8F0
int sub_000000014037B8F0(Game*game,int event,Unit*unit,Unit*defender,Damage*damage,unsigned packed,int unused,int context){if(!unit||!defender||!damage)return 0;if(EffectiveStat(unit,packed>>16,(unsigned short)packed)<=0)return 0;int chance=64;if(defender->type==1){auto row=MonsterRecord(game->version,defender->classId);if(row){if(row->flags&8)chance=32;else if(row->flags&4)chance=128;}}if((int)(Random(&unit->seed)&127)>=chance)return 0;damage->result|=8;return 1;}
