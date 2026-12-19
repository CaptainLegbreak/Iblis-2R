#include "D2Assert.h"
struct Unit{char pad[0x124];unsigned flags;char pad128[4];int context,node;};struct Game{char pad[0x106];unsigned char version;};struct Record_1401B7560{char pad[0x112];signed char petType;char pad113;unsigned petMax;char pad118[0x78];unsigned calc[4];char pad1A0[0x14C];};
struct Tables{char pad[0x11E8];Record_1401B7560*skills;unsigned long long skillCount;char pad11F8[0x108];int petCount;};struct Slot{Tables*tables;void*unused;};extern Slot g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs actual source-proven currentDWORD pettypecount1300, same four16B tableslots/index.
// Complete alreadyverified06CD90 source reused private/noinline, not a fakeclobber; exact ownVA comparison required.
__declspec(noinline)
// 0x000000014006CD90
static Record_1401B7560* sub_000000014006CD90(unsigned char nVersion,int nId){D2_ASSERT(nVersion>=1&&nVersion<=3);if(nId>=0){auto tables=g_aDataTables[nVersion].tables;if((unsigned long long)nId<tables->skillCount)return&tables->skills[nId];}return nullptr;}

int GetSummon(Unit*,int,int,int,int*,int*,int*); // 0x00000001403B6880
// iblis: differs complete actual primary/verified93847 summon API fourthformal is32-bit skilllevel; olderdefinition's opaque void*placeholder explicitly said originalsource typeunresolved. Allseven slots retained, no unusedargument omitted.
int Coords(Game*,Unit*,int*,int*); // 0x00000001403B4750
int Evaluate(unsigned char,Unit*,unsigned,int,int); // 0x00000001402C1610
// iblis: differs actualordinarycaster/unsignedcalcbit view, fullfiveformals.
struct SummonArg{SummonArg(){flags=0;owner=nullptr;id=0;reserved12=0;x=0;y=0;reserved2C=0;ai=0;mode=0;type=0;max=0;}unsigned long long flags;Unit*owner;short id,reserved12;int ai,mode,x,y,type,max,reserved2C;};
Unit* Summon(Game*,SummonArg*); // 0x00000001403B4DD0
void UpdateAI(Game*,Unit*,int,int); // 0x00000001404367B0
void BaseStats(Game*,Unit*,Unit*,int,int); // 0x000000014045D090
void Passive(Game*,Unit*,Unit*,int,int,int,int); // 0x000000014045C8F0
// All modern fullsource5775990 +primary785 ordinary summon/base/passive roles, including actual context sixthslot.
__forceinline int PetCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->petCount;}
inline int Node(Unit*u){D2_ASSERT(u);return u->node;}
// Complete primaryDruid785/005C7390 andfullsupported575990, actualfield-by-field48B summonargumentctor, currentDWORD1300count andretailasserts; no invented old93847 narrow/assertcode.
// 0x0000000140467800
int SKILLS_SrvDo119_DruidSummon(Game*g,Unit*u,int skill,int level){auto row=(const Record_1401B7560*)sub_000000014006CD90(g->version,skill);if(!row)return 0;int mode;const int id=GetSummon(u,0,skill,level,&mode,nullptr,nullptr);if(id<0)return 0;const int type=row->petType;if(type<0||type>=PetCount(g->version))return 0;unsigned char petType=row->petType;if(petType>=PetCount(g->version))petType=0;if(u)u->flags|=0x40;int x,y;if(!Coords(g,u,&x,&y))return 0;SummonArg args;args.owner=u;args.id=(short)id;args.ai=0;args.mode=mode;args.type=petType;args.max=Evaluate(g->version,u,row->petMax,skill,level);auto pet=Summon(g,&args);if(!pet)return 0;UpdateAI(g,pet,0,Node(u));const int n=Evaluate(g->version,u,row->calc[1],skill,level);BaseStats(g,u,pet,n<1?1:n,level);Passive(g,u,pet,skill,level,u?u->context:-1,0);return 1;}
