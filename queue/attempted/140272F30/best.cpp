#include "D2Assert.h"
// Complete MonsterTbls3272 primary, modern28B Equip/508B MonStats and actual typed40B callback. Full matched7D2F30 source inlined as retail does.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2TxtRowVector{void*pData;Size nSize;Size nCapacity;__forceinline D2TxtRowVector():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2TxtRowVector* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};
extern void* gpRowFunctorVTable[]; // 0x000000014163D178
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
void D2TxtRowVector_MoveFrom(D2TxtRowVector*,D2TxtRowVector*); // 0x0000000140254C30
struct MonStats{char before[0x5E];short equip;char after[0x1FC-0x60];};
struct Equip{short monster,level;unsigned char onInit;unsigned int items[3];signed char loc[3];unsigned char mods[3];};
static_assert(sizeof(Equip)==28&&sizeof(MonStats)==508,"current records");
struct Tables{char gap0[0x38];void*bodyLink;char gap40[0x218];void*itemsLink;char gap260[0xD30];D2TxtRowVector monStats;void*monLink;char gapFB0[0x318];D2TxtRowVector equip;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
struct Pair_140761FF0
{
    unsigned int nKey;
    int nValue;
};

struct Table_140761FF0
{
    Pair_140761FF0* pEntries;
    unsigned long long nCount;
};

// Looks a key up in a table of {key, value} pairs sorted by key (binary search for the first key not below it) and
// returns its value, or -1 when the key is not there.
// Actual matched7D2F30 ordinary binary-search body, inlined across files by retail LTCG.
inline int LookupCode(const Table_140761FF0* pTable, unsigned int nKey)
{
    Pair_140761FF0* pFirst = pTable->pEntries;
    Pair_140761FF0* pLast = pTable->pEntries + pTable->nCount;
    while (pFirst != pLast)
    {
        Pair_140761FF0* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nKey < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pTable->pEntries + pTable->nCount && pFirst->nKey == nKey)
        return pFirst->nValue;
    return -1;
}

// 0x0000000140272F30
void DATATBLS_LoadMonEquipTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "monster",22,0,0,&table->monLink },
{ "level",3,0,2,nullptr },
{ "oninit",4,0,4,nullptr },
{ "item1",9,0,8,&table->itemsLink },
{ "loc1",13,0,20,&table->bodyLink },
{ "mod1",4,0,23,nullptr },
{ "item2",9,0,12,&table->itemsLink },
{ "loc2",13,0,21,&table->bodyLink },
{ "mod2",4,0,24,nullptr },
{ "item3",9,0,16,&table->itemsLink },
{ "loc3",13,0,22,&table->bodyLink },
{ "mod3",4,0,25,nullptr },
{ "end",0,0,0,nullptr }
 };
 {
  D2TxtRowVector rows;Callback callback(gpRowFunctorVTable,&rows);
  DATATBLS_CompileTxt(version,"monequip","monequip","monequip",fields,28,&callback);
  D2TxtRowVector result;D2TxtRowVector_MoveFrom(&result,&rows);FreeVector(&rows);
  auto target=&table->equip;
  if(target!=&result){FreeVector(target);D2TxtRowVector_MoveFrom(target,&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,result.pData);}
 }
 D2_ASSERT(table->equip.nSize<32767);
 for(int i=0;i<(int)g_aDataTables[version].table->monStats.nSize;++i)((MonStats*)table->monStats.pData)[i].equip=-1;
 for(Size i=0;i<table->equip.nSize;++i){
  Equip*equip=(Equip*)table->equip.pData+i;
  if(equip->monster>=0&&equip->monster<(int)g_aDataTables[version].table->monStats.nSize){
   auto mon=(MonStats*)table->monStats.pData+equip->monster;if(mon->equip<0)mon->equip=(short)i;
   signed char*location=equip->loc;unsigned int*item=equip->items;unsigned int*end=equip->items+3;
   do{if(*location<=0||*location>=11)*location=0;else if(*item!=0x20202020&&LookupCode((const Table_140761FF0*)table->itemsLink,*item)<0)*location=0;++item;++location;}while(item!=end);
  }
 }
}

