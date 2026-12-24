// Full primary MonsterTbls.cpp1499 CreateItemTypeTreasureClasses.
// Local modern table/count/record offsets and condition flags ported from the complete current flow.
#include "D2Assert.h"
using Size=unsigned long long;
struct Info{int classic,probability;unsigned short itemId,txtRow;unsigned char flags,conditions;short quality[6],reserved;};
struct InfoVector{Info*data;Size size,capacity;};
struct Treasure{short group,level,firstSeason,lastSeason;int quest,questEx,classic,probability,picks,noDrop,condition;unsigned char flags,conditions;short quality[6];short reserved[3];InfoVector info;};
static_assert(sizeof(Treasure)==80,"current TC record stride");
struct TypeRecord{char data[0xE8];};
struct Item{char data[0x1C0];};
struct CodeEntry{char code[4];int index;};
struct Linker{CodeEntry*data;Size size;};
struct Tables{char gap[0x1360];Linker*typesLink;TypeRecord*types;Size typeCount;char gap2[0x15C0-0x1378];Item*items;Size itemCount;};
struct Slot{Tables*tables;void*other;};
extern Slot g_aDataTables[]; // 0x0000000141D259C0
extern unsigned short g_TreasureClassItemTypes; // 0x0000000141D70680
Treasure* sub_000000014026A680(unsigned char,const char*); // 0x000000014026A680
int sub_000000014022CB10(unsigned char,int,int); // 0x000000014022CB10
TypeRecord* sub_0000000140226B90(unsigned char,int); // 0x0000000140226B90
void sub_00000001402753F0(InfoVector*,Size); // 0x00000001402753F0
void sub_000000014026A7E0(Treasure*,Info*,int,int); // 0x000000014026A7E0
int sub_0000000140B57420(char*,Size,const char*,...); // 0x0000000140B57420
// Known ordinary opaque roles: AddTC, item-type membership, TCInfo resize, probability propagation.
__forceinline TypeRecord*GetType(Slot*slot,int id){if(id>=0){auto t=slot->tables;if((Size)id<t->typeCount)return t->types+id;}return nullptr;}
__forceinline Item*GetItem(Slot*slot,int id){auto t=slot->tables;if((unsigned)id<(unsigned)t->itemCount)return t->items+(unsigned)id;return nullptr;}
__forceinline bool GetCode(Linker*link,int id,char*out){if((Size)id>=link->size)return false;auto first=link->data;auto end=first+link->size;for(;first!=end;++first)if(first->index==id){for(int i=0;i<4;++i)out[i]=first->code[i]==' '?0:first->code[i];out[4]=0;return true;}return false;}
// 0x000000014026A8F0
void sub_000000014026A8F0(unsigned char version){
 D2_ASSERT(version>=1&&version<=3);
 auto slot=&g_aDataTables[version];auto tables=slot->tables;
 sub_000000014026A680(version,"");auto items=slot->tables;
 char name[32],code[8];
 for(int i=0;;++i){if(i>=(int)slot->tables->typeCount)break;auto type=GetType(slot,i);if(!type)break;
  if(type->data[0x1D]){++g_TreasureClassItemTypes;int level=3;do{
   if(GetCode(tables->typesLink,i,code)){sub_0000000140B57420(name,sizeof(name),"%s%d",code,level);auto record=sub_000000014026A680(version,name);
    if(record){record->picks=1;record->group=0;record->level=(short)(level-3);
     for(Size j=0;j<items->itemCount;++j){auto item=GetItem(slot,(int)j);
      if(item&&!item->data[0x13A]&&item->data[0x143]&&sub_000000014022CB10(version,(int)j,i)
       &&(i==38||!sub_000000014022CB10(version,(int)j,38))&&(unsigned char)item->data[0x10D]>level-3&&(unsigned char)item->data[0x10D]<=(unsigned)level){
       auto itemType=sub_0000000140226B90(version,*reinterpret_cast<short*>(item->data+0x12E));
       if(itemType){int rarity=(unsigned char)itemType->data[0x1E];int probability=rarity>1?rarity:1;
        Size index=record->info.size;sub_00000001402753F0(&record->info,index+1);
        record->info.data[index].classic=record->classic;record->info.data[index].probability=record->probability;
        auto info=record->info.data+index;info->itemId=(unsigned short)j;
        if(*reinterpret_cast<unsigned short*>(item->data+0xFE)>=100)info->flags|=0x10;
        if(*reinterpret_cast<int*>(item->data+0x104)!=-1){record->flags|=0x80;info->flags|=0x40;info->conditions|=4;}
        sub_000000014026A7E0(record,info,probability,*reinterpret_cast<unsigned short*>(item->data+0xFE)>=100);
       }
      }
     }
    }
   }
   level+=3;
  }while(level<=96);}
 }
}

