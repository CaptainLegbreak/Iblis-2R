#include "D2Assert.h"
// Full Items.cpp1731..1806 gamble-cost algorithm; current argument order(item,level).
struct Unit_1402281C0 { unsigned type,cls; char gap[0x1BD - 0x8]; unsigned char version; };
struct Record_140214DE0 {
 char gap0[0x80];unsigned code,normalCode,uberCode,ultraCode;
 char gap90[0xDC - 0x90];int gambleCost;char gapE0[8];int cost,minStack,maxStack;
 char gapF4[0x10D - 0xF4];unsigned char level;char tail[0x1C0 - 0x10E];
};
struct Table_140761FF0;
int sub_00000001402281C0(Unit_1402281C0*); // 0x00000001402281C0
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned int); // 0x0000000140214DE0
int sub_0000000140761FF0(const Table_140761FF0*,unsigned int); // 0x0000000140761FF0
struct D2DataTablesStrc {char prefix[0x220];const Table_140761FF0* itemLinker;char gap260[0x15A0 - 0x228];Record_140214DE0* items;unsigned itemCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* table;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
static __forceinline unsigned char Version(Unit_1402281C0* u){if(u)return u->version;return 0;}
static __forceinline D2DataTablesStrc* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
// Complete ItemTbls.cpp669 lookup; unused output index remains real source semantics.
static __forceinline Record_140214DE0* ItemFromCode(unsigned char v,unsigned code,int* out){auto t=GetTables(v);int id=sub_0000000140761FF0(t->itemLinker,code);if(id<0){*out=0;return nullptr;}*out=id;return &t->items[id];}
// 0x0000000140229C20
int sub_0000000140229C20(Unit_1402281C0* item,int level){
 const unsigned normalCode=sub_00000001402281C0(item);
 const int normalId=sub_0000000140761FF0(GetTables(Version(item))->itemLinker,normalCode);
 auto record=sub_0000000140214DE0(item->version,normalId);D2_ASSERT(record);
 const unsigned uberCode=record->uberCode,ultraCode=record->ultraCode;
 int uberId=0,ultraId=0,uberChance=0,ultraChance=0,uberCost=0,ultraCost=0;
 if(record->code==0x206E6972||record->code==0x20756D61)return record->gambleCost;
 const int stack=record->maxStack+record->minStack;int count=stack/2;if(count<1)count=1;
 const int baseCost=count*record->cost;const int itemLevel=record->level;
 if(uberCode&&record->uberCode!=0x20202030){auto uber=ItemFromCode(item->version,uberCode,&uberId);if(uber){
  // Current retail local expression scales directly by50 (rather than legacy100/2).
  uberChance=50*(level-uber->level)+1;if(uberChance<0)uberChance=0;uberCost=uber->cost;
 }}
 if(ultraCode&&record->ultraCode!=0x20202030){auto ultra=ItemFromCode(item->version,ultraCode,&ultraId);if(ultra){
  ultraChance=25*(level-ultra->level)+1;if(ultraChance<0)ultraChance=0;ultraCost=ultra->cost;
 }}
 const int base=(uberChance*uberCost+ultraChance*ultraCost+baseCost*(10000-ultraChance-uberChance))/10000;
 if(level<=5)level=5;
 return ((2*level+1)/3+20)*(base+(250*(level+((itemLevel-45)<0?0:(itemLevel-45))-itemLevel/2))/3)/15;
}
