#include "D2Assert.h"
// Complete ItemTbls1762 loader and nested equivalence1718, modern schema corroborated by same full ordinary flow.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual supported40B storage and vector-before-vtable constructor phase, from2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014163C060[]; // 0x000000014163C060
struct IAllocator_415AEB00;
struct AllocatorVTable {void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*vtable;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void sub_0000000140203F60(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs complete modern32B schema and40B callback physical views; all seven actual slots retained.
void sub_0000000140220000(D2VectorStrc*,D2VectorStrc*); // 0x0000000140220000
void* sub_0000000140761F90(); // 0x0000000140761F90
// Current no-input linker creation API follows independently corroborated whole MonType and ItemTypes callers.
struct Linker{void*entries;Size count;};
int sub_0000000140762060(Linker*,unsigned); // 0x0000000140762060
// Primary ordinary AddLinkCode role; result ignored, actual two current inputs retained.
struct Array_140206DA0{unsigned*pData;Size nCount;Size nCapacity:63;Size bNotOwned:1;};
void sub_0000000140206DA0(Array_140206DA0*,Size); // 0x0000000140206DA0
extern int g_dwBitMasks[]; // 0x0000000141578EC0
struct ItemType{unsigned code;short equiv1,equiv2;char rest[0xE8-8];};
struct Tables {
 char gap[0x18];void*playerLink;char gap2[0x38-0x20];void*bodyLink;
 char gap3[0x58-0x40];void*storeLink;char gap4[0x1338-0x60];void*uiLink;
 char gap5[0x1358-0x1340];void*runeLink;Linker*typeLink;D2VectorStrc types;
 int words;Array_140206DA0 bits;
};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs current source-proven item-type fields, common16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140B3AC60();a->vtable->Free(a,memory);v->pData=nullptr;}}
__forceinline int Nested(unsigned char version,int first,int second){
 if(second<=0)return 1;
 auto table=g_aDataTables[version].table;
 if(first<=0||Size(first)>=table->types.nSize)return 0;
 // non-original: pointer-width signed DFS index, bounded below126 by the unchanged push guard.
 int parents[128];parents[0]=first;long long count=1;
 do{
  int value=parents[--count];
  if(second==value)return 1;
  if(Size(value)>=table->types.nSize||count>124)return 0;
  auto record=static_cast<ItemType*>(table->types.pData)+value;
  short firstParent=record->equiv1;
  if(firstParent>0){short secondParent=record->equiv2;parents[count++]=firstParent;if(secondParent)parents[count++]=secondParent;}
 }while(count);
 return 0;
}
// 0x000000014021DC60
void DATATBLS_LoadItemTypesTxt(unsigned char version){
 D2_ASSERT(version>=1&&version<=3);
 auto table=g_aDataTables[version].table;
 Linker**typeLink=&table->typeLink;
 D2BinFieldStrc fields[]={
 {"code",10,0,0,typeLink},{"equiv1",15,0,4,typeLink},{"equiv2",15,0,6,typeLink},
 {"repair",4,0,8,nullptr},{"body",4,0,9,nullptr},{"bodyloc1",13,0,10,&table->bodyLink},{"bodyloc2",13,0,11,&table->bodyLink},
 {"shoots",15,0,12,typeLink},{"quiver",15,0,14,typeLink},
 {"throwable",4,0,16,nullptr},{"reload",4,0,17,nullptr},{"reequip",4,0,18,nullptr},{"autostack",4,0,19,nullptr},
 {"magic",4,0,20,nullptr},{"rare",4,0,21,nullptr},{"normal",4,0,22,nullptr},{"beltable",4,0,23,nullptr},
 {"MaxSockets1",4,0,24,nullptr},{"MaxSocketsLevelThreshold1",4,0,27,nullptr},
 {"MaxSockets2",4,0,25,nullptr},{"MaxSocketsLevelThreshold2",4,0,28,nullptr},{"MaxSockets3",4,0,26,nullptr},
 {"treasureclass",4,0,29,nullptr},{"rarity",4,0,30,nullptr},{"staffmods",13,0,31,&table->playerLink},
 {"class",13,0,32,&table->playerLink},{"storepage",13,0,33,&table->storeLink},{"varinvgfx",4,0,34,nullptr},
 {"invgfx1",1,31,35,nullptr},{"invgfx2",1,31,67,nullptr},{"invgfx3",1,31,99,nullptr},
 {"invgfx4",1,31,131,nullptr},{"invgfx5",1,31,163,nullptr},{"invgfx6",1,31,195,nullptr},
 {"UICategory",23,0,227,&table->uiLink},{"RunewordCategory1",23,0,228,&table->runeLink},
 {"RunewordCategory2",23,0,229,&table->runeLink},{"Restricted",4,0,230,nullptr},{"end",0,0,0,nullptr}
 };
 *typeLink=static_cast<Linker*>(sub_0000000140761F90());
 {
  D2VectorStrc rows;Callback callback(g_000000014163C060,&rows);
  sub_0000000140203F60(version,"ItemTypes","ItemTypes","ItemTypes",fields,232,&callback);
  D2VectorStrc result;sub_0000000140220000(&result,&rows);FreeVector(&rows);
  auto target=&table->types;
  if(target!=&result){FreeVector(target);sub_0000000140220000(target,&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140B3AC60();a->vtable->Free(a,result.pData);}
 }
 Linker*linker=*typeLink;D2_ASSERT(linker);
 if(!linker->count){
  auto first=static_cast<ItemType*>(table->types.pData);auto end=first+table->types.nSize;
  for(auto p=first;p!=end;++p)sub_0000000140762060(linker,p->code);
 }
 table->words=static_cast<int>((table->types.nSize+31)/32);
 sub_0000000140206DA0(&table->bits,Size(static_cast<long long>(table->words))*table->types.nSize);
 for(Size i=0;i<table->types.nSize;++i){
  unsigned* bits=table->bits.pData+static_cast<long long>(table->words)*i;
  for(Size j=0;j<table->types.nSize;++j){if(Nested(version,static_cast<int>(i),static_cast<int>(j)))bits[j>>5]|=g_dwBitMasks[j&31];}
 }
}
