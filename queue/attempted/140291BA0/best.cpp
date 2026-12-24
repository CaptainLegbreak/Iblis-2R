#include "D2Assert.h"
// Full primary Common/SKILLS/Skills.cpp3083 GetUseState with actual modern skill/stat/charge layout.
struct SkillRecord{short id;char gap2[0x22];unsigned flags;char gap28[0x1FC];short startMana;char gap226[8];unsigned char comboRequired;};
struct Skill{SkillRecord*record;char gap8[0x30];int level;char gap3C[8];int owner;};
struct StatList{char gap0[0x1C];int flags;char gap20[0xB10];unsigned stateBits;};
struct Unit{unsigned type;char gap4[0x84];StatList*stats;char gap90[0x12D];unsigned char version;};
struct ItemData;
struct Item{unsigned type;int classId,id;char gapC[4];ItemData*data;};
struct ItemData{char gap0[0xB0];Item*next;};
struct Inventory{unsigned signature;char gap4[0xC];Item*first;};
struct Table{char gap0[0x2D0];int statesCount;char gap2D4[0x122C];int*experience;};
struct Slot{Table*table;void*unused;};
extern Slot g_tables[4]; // 0x141E14C40
struct StatRecord;
StatRecord* GetStatRecord(unsigned char,int); // 0x1400F94C0
int Total(StatList*,int,StatRecord*); // 0x140250F10
int LayerStat(Item*,int,unsigned short); // 0x140254590
Inventory* GetInventory(Unit*); // 0x14027D6D0
int Quantity(Unit*,Skill*); // 0x140290480
bool Weapon(Unit*,Skill*); // 0x140290910
bool Shape(Unit*,SkillRecord*); // 0x140290A90
int Delay(Unit*,Skill*); // 0x140290BE0
// Ordinary modern sum of owned skill-linked stat350, independently corroborated by matched44BFB0/44D0B0 threshold callers.
int Combo(Unit*); // 0x140291880
bool Mana(Unit*,Skill*,int,int); // 0x140291FA0
int Bonus(Unit*,Skill*,int); // 0x140292180
__forceinline Table* Tables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_tables[v].table;}
__forceinline int Level(Unit*u,Skill*s,bool bonus){if(!u||!s)return 0;int level=s->level;if(bonus&&s->owner==-1)level+=Bonus(u,s,0);if(level<0)level=0;int maximum=Tables(u->version)->experience[0];return level<maximum?level:maximum;}
__forceinline int Stat(Unit*u,int id){auto list=u->stats;if(!list)return 0;auto r=GetStatRecord(u->version,id);if(!r)return 0;return Total(list,id<<16,r);}
__forceinline int Inferno(Unit*u){switch(u->type){case 0:case 1:case 3:break;default:return 0;}if(Tables(u->version)->statesCount<=12)return 0;auto list=u->stats;if(!list)return 0;if(list->flags>=0)return 0;return list->stateBits&0x1000;}
__forceinline bool StartMana(Unit*u,Skill*s){if(!u||u->type!=0||s->record->startMana<=0||Stat(u,8)>=(int)s->record->startMana<<8||Inferno(u))return true;return false;}
__forceinline bool Charges(Unit*u,Skill*s){if(!u||!s)return false;auto inventory=GetInventory(u);if(!inventory)return true;if(s->owner==-1)return true;const int id=s->record->id;const int layer=(id<<6)+(Level(u,s,false)&63);Item*item=inventory->signature==0x1020304?inventory->first:nullptr;for(;item;){if(item->type!=4)break;if(item->id==s->owner)return (LayerStat(item,204,(unsigned short)layer)&255)>0;auto data=item->data;item=data?data->next:nullptr;}return true;}
// 0x140291BA0
int sub_0000000140291BA0(Unit*u,Skill*s){D2_ASSERT(s);if(!s->record||!(s->record->flags&(1u<<10)))return 3;if(!Level(u,s,true))return 7;if(s->record->flags&(1u<<5))return 6;if(s->record->flags&(1u<<4))return 5;if(!Quantity(u,s))return 2;if(!Weapon(u,s))return 2;const int mana=Stat(u,8);const int life=Stat(u,6);if(!Mana(u,s,life,mana))return 1;if(!Shape(u,s->record))return 4;if(!StartMana(u,s))return 1;if(!Charges(u,s))return 2;if(!Delay(u,s))return 8;if(u->type==0&&(s->record->flags&8)){int need=s->record->comboRequired;if(Combo(u)<need)return 4;}return 0;}
