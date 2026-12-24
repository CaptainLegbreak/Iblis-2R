// Full MonsterUnique.cpp1206 aura initializer antecedent with observed modern weighted two-variant rows and extra stat-list pass.
// Modern row/monster-data physical views are labelled adaptations; no original type identity asserted.
struct StatRow;struct StatList{char p0[0x1C];int flags;char p20[0x48];StatList*next;char p70[0x60];StatList*last;};
struct MonsterData{char p0[0x18];unsigned short nameSeed,flags;char p1C[0xE];unsigned short boss;};
struct Unit{int type,cls,id;char pC[4];MonsterData*monster;char p18[0x70];StatList*stats;char p90[0x12D];unsigned char version;};
struct Aura{int add,mul,div,skill;};struct AuraRow{int level,weight;Aura basic,variant;};
static_assert(sizeof(AuraRow)==40,"observed current row stride");
extern AuraRow g_aAuras[7]; // 0x000000014164D0D0
extern AuraRow g_aExtraAuras[4]; // 0x000000014164D200
StatRow* FindStat(unsigned char,int); // 0x00000001400F94C0
int Total(StatList*,int,StatRow*); // 0x0000000140250F10
void FreeList(unsigned char,StatList*); // 0x0000000140253270
StatList* AllocList(int,int,int,unsigned); // 0x0000000140253420
void Post(Unit*,StatList*,int); // 0x0000000140253E30
void SetListStat(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void ClearList(unsigned char,StatList*); // 0x0000000140254950
void Assign(Unit*,int,int,int); // 0x00000001403B3D90
void SetSkills(Unit*,int,int,int); // 0x00000001403B5790
__forceinline int Stat(Unit*u,int id){auto s=u->stats;if(!s)return 0;auto r=FindStat(u->version,id);if(!r)return 0;return Total(s,id<<16,r);}
__forceinline MonsterData*Data(Unit*u){if(u&&u->type==1)return u->monster;return nullptr;}
__forceinline unsigned short Name(Unit*u){auto p=Data(u);return p?p->nameSeed:0;}
__forceinline unsigned short Boss(Unit*u){auto p=Data(u);return p?p->boss:0;}
__forceinline int Has(Unit*u,unsigned short flags){auto p=Data(u);return p&&(p->flags&flags);}
struct Seed{unsigned low,high;};
__forceinline unsigned Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;if((max-1)&max)return Random(s)%max;return Random(s)&(max-1);}
__forceinline unsigned RollName(unsigned short name,int max){Seed seed;seed.low=name;seed.high=666;return Limited(&seed,max);}
__forceinline int Select(AuraRow*rows,int count,int level,unsigned choice){for(int i=0;i<count;++i){if(rows[i].level<=level&&rows[i].weight>0){if((int)choice<rows[i].weight)return i;choice-=rows[i].weight;}}return -1;}
__forceinline Aura*Variant(Unit*u,AuraRow*r){if(Has(u,0x800)&&r->variant.skill!=-1)return &r->variant;return &r->basic;}
__forceinline int Level(Aura*r,int level){int n=(r->add+level)*r->mul/r->div;if(n<1)n=1;else if(n>99)n=99;return n;}
__forceinline StatList*FindList(Unit*u){auto s=u->stats;if(!s||s->flags>=0)return nullptr;for(auto p=s->last;p;p=p->next)if(p->flags&0x10000)return p;return nullptr;}
// 0x00000001403D5BE0
void sub_00000001403D5BE0(Unit*u,int unusedMod,int unique){
 if(!u||u->type!=1||!unique)return;
 if((unsigned short)u->cls==0x2C0){SetSkills(u,123,20,1);Assign(u,0,123,-1);return;}
 int level=Stat(u,12);if(level<=0)level=1;
 unsigned short seed=Name(u);int index;if(Boss(u)==37)index=5;else index=Select(g_aAuras,7,level,RollName(seed,level<20?6:7));
 int skill=0;if(index>=0){auto a=Variant(u,&g_aAuras[index]);SetSkills(u,a->skill,Level(a,level),1);skill=a->skill;}Assign(u,0,skill,-1);
 if(Has(u,0x200)){
  auto list=FindList(u);int selected=Select(g_aExtraAuras,4,level,RollName(seed,3));
  if(selected>=0){AuraRow row=g_aExtraAuras[selected];auto a=Variant(u,&row);int n=Level(a,level);
   if(!list){list=AllocList(0,0,u->type,u->id);if(!list)return;Post(u,list,1);}else ClearList(u->version,list);
   SetListStat(u->version,list,151,n,(unsigned short)a->skill);
  }else if(list&&list->flags>=0)FreeList(u->version,list);
 }
}
