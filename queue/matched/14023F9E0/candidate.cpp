#include "D2Assert.h"
// Source-backed modern ActInfo adapter of complete supported generic row-loader template. Independently exact LoadSomeTxts23DC40 proves actcode rowsE0/linkF8 and140B actDetails100; fullsource-positive Levels29E040 proves same1498 level-name linker used by town/start/waypoints.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141725EC0[]; // 0x0000000141725EC0
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_14024D3B0;
void sub_000000014024D3B0(Array_14024D3B0* pThis, Array_14024D3B0* pOther);   // 0x000000014024D3B0
struct Tables{char beforeActs[0x100];D2VectorStrc acts;char beforeLevels[0x1498-0x118];void*levelNames;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual16B dataset slot and source-proven act-info/level-name fields.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x000000014023F9E0
void sub_000000014023F9E0(unsigned char version){
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
  {"town",21,0,0,&table->levelNames},
  {"start",21,0,4,&table->levelNames},
  {"maxnpcitemlevel",2,0,8,nullptr},
  {"classlevelrangestart",22,0,12,&table->levelNames},
  {"classlevelrangeend",22,0,16,&table->levelNames},
  {"wanderingnpcstart",2,0,20,nullptr},
  {"wanderingnpcrange",2,0,24,nullptr},
  {"commonactcof",1,63,40,nullptr},
  {"wanderingMonsterPopulateChance",2,0,28,nullptr},
  {"wanderingMonsterRegionTotal",2,0,32,nullptr},
  {"wanderingPopulateRandomChance",2,0,36,nullptr},
  {"waypoint1",21,0,104,&table->levelNames},
  {"waypoint2",21,0,108,&table->levelNames},
  {"waypoint3",21,0,112,&table->levelNames},
  {"waypoint4",21,0,116,&table->levelNames},
  {"waypoint5",21,0,120,&table->levelNames},
  {"waypoint6",21,0,124,&table->levelNames},
  {"waypoint7",21,0,128,&table->levelNames},
  {"waypoint8",21,0,132,&table->levelNames},
  {"waypoint9",21,0,136,&table->levelNames},
  {"end",0,0,0,nullptr},
 };
 D2VectorStrc rows;Callback callback(g_0000000141725EC0,&rows);
 DATATBLS_CompileTxt(version,"actinfo","actinfo","actinfo",fields,140,&callback);
 D2VectorStrc result;sub_000000014024D3B0((Array_14024D3B0*)&result, (Array_14024D3B0*)&rows);FreeVector(&rows);
 auto target=&table->acts;
 if(target!=&result){FreeVector(target);sub_000000014024D3B0((Array_14024D3B0*)target, (Array_14024D3B0*)&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
}
