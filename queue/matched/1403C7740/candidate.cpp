// Positively identified through actual32-slot skill event table14164C5B0 and full primary SkillItem body. Ordinary offline gameplay; noncrypto seed.
struct Game{char pad[0x106];unsigned char version;};struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Seed{unsigned low,high;};struct MonsterData{char pad[0x1A];unsigned char flags;};
struct Unit{int type,classId,id;char padC[4];MonsterData* data;char pad18[0x10];Seed seed;char pad30[0x58];StatList* stats;char pad90[0x9C];int context;char pad130[0x8D];unsigned char version;};
struct Damage{unsigned hit;unsigned short result;};
int EffectiveStat(Unit*,int,unsigned short); // 0x0000000140254600
inline unsigned Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
Record_1400F94C0* StatCost(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void DimVision(Game*,Unit*,Unit*,int); // 0x000000014045B2A0
// Actual StatsEx UnitGetStatValue full null/record guard and opaque actual stat-record view.
inline int UnitStat(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto stats=u->stats;if(!stats)return 0;auto record=StatCost(u->version,stat);if(!record)return 0;return GetTotal(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
// Primary Codex SkillItem.cpp750/005BFAA0 Stupidity. D2R's actual eighth event context is temporarily published at attacker12C then restored around ordinary DimVision, full physical eighthslot retained.
// 0x00000001403C7740
int sub_00000001403C7740(Game*game,int event,Unit*attacker,Unit*unit,Damage*damage,unsigned packed,int level,int context){if(!attacker||!unit||unit->type!=1)return 0;int value=EffectiveStat(attacker,packed>>16,(unsigned short)packed);if(!value)return 0;const int attackerLevel=UnitStat(attacker,12,0);int chance=5*(attackerLevel+4*value-UnitStat(unit,12,0)+6);if(event==6&&chance>0)chance/=3;chance=D2_MIN(D2_MAX(chance,1),99);int roll=(int)(Random(&attacker->seed)%100);if(roll>=chance)return 0;int effectLevel=(chance-roll)/5+1;effectLevel=D2_MIN(D2_MAX(effectLevel,1),20);int old=attacker->context;attacker->context=context;DimVision(game,attacker,unit,effectLevel);attacker->context=old;return 1;}
