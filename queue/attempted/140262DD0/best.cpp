#include "D2Assert.h"
// Complete primary ItemTbls1604 Properties plus supported modern PropertyGroups record/code views from93847 unpaired3D3F10/2D9670. Opaque ordinary linker/parser APIs retained.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct Property{char data[48];};struct Group;
// Actual distinct row-vector template instantiations for48B Properties and200B Groups.
template<class T>struct Rows{T*pData;Size nSize;Size nCapacity;__forceinline Rows():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;void* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,void*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141728238[]; // 0x0000000141728238
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
void sub_0000000140267480(Rows<Property>*,Rows<Property>*); // 0x0000000140267480
struct Linker{char before[0x28];Size count;};
struct PropertyCode{short index;unsigned short type;};
struct GroupEntry{PropertyCode code;int parMin,parMax,modMin,modMax,chance;};
struct Group{unsigned id;unsigned char pickMode;GroupEntry entries[8];};
static_assert(sizeof(Group)==200,"supported modern group record");
struct Tables{char before[0x278];Rows<Property> properties;Rows<Group> groups;Linker*propertyLink,*groupLink;char after[0xFF0];void*statsLink;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
template<class T>__forceinline void FreeVector(Rows<T>*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
extern void* groupVtable[]; // 0x0000000141728388
void sub_000000014024C6B0(Rows<Group>*,Rows<Group>*); // 0x000000014024C6B0
void* sub_00000001407D2ED0(); // 0x00000001407D2ED0
void sub_000000014025BE40(unsigned char,const char*,void*,int); // 0x000000014025BE40
void sub_000000014025BD40(unsigned char,const char*,void*,int); // 0x000000014025BD40
const char* sub_00000001407D30E0(void*,int); // 0x00000001407D30E0
int sub_00000001407D3200(void*,const char*); // 0x00000001407D3200
// iblis: differs actual full index view from independently matched25BD40; low16-only parser25BE40 declares short.
void sub_00000001407D0360(const char*,...); // 0x00000001407D0360
// iblis: differs same ordinary logging entry, actual format consumes integer/string varargs here; existingonearg caller uses no variadic values.
extern unsigned char gCheckDuplicateProperties; // 0x0000000141D67941
// 0x0000000140262DD0
void DATATBLS_LoadPropertiesTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "code",17,0,0,&table->propertyLink },
{ "set1",4,0,2,nullptr },
{ "val1",3,0,10,nullptr },
{ "func1",4,0,24,nullptr },
{ "stat1",22,0,32,&table->statsLink },
{ "set2",4,0,3,nullptr },
{ "val2",3,0,12,nullptr },
{ "func2",4,0,25,nullptr },
{ "stat2",22,0,34,&table->statsLink },
{ "set3",4,0,4,nullptr },
{ "val3",3,0,14,nullptr },
{ "func3",4,0,26,nullptr },
{ "stat3",22,0,36,&table->statsLink },
{ "set4",4,0,5,nullptr },
{ "val4",3,0,16,nullptr },
{ "func4",4,0,27,nullptr },
{ "stat4",22,0,38,&table->statsLink },
{ "set5",4,0,6,nullptr },
{ "val5",3,0,18,nullptr },
{ "func5",4,0,28,nullptr },
{ "stat5",22,0,40,&table->statsLink },
{ "set6",4,0,7,nullptr },
{ "val6",3,0,20,nullptr },
{ "func6",4,0,29,nullptr },
{ "stat6",22,0,42,&table->statsLink },
{ "set7",4,0,8,nullptr },
{ "val7",3,0,22,nullptr },
{ "func7",4,0,30,nullptr },
{ "stat7",22,0,44,&table->statsLink },
{ "uiRangeType",3,0,46,nullptr },
{ "end",0,0,0,nullptr }
 };
 table->propertyLink=(Linker*)sub_00000001407D2ED0();
 {
  Rows<Property> rows;Callback callback(g_0000000141728238,&rows);
  DATATBLS_CompileTxt(version,"Properties","Properties","Properties",fields,48,&callback);
  Rows<Property> result;sub_0000000140267480(&result,&rows);FreeVector(&rows);
  auto target=&table->properties;
  if(target!=&result){FreeVector(target);sub_0000000140267480(target,&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 D2BinFieldStrc groupFields[]={
{ "code",18,0,0,&table->groupLink },
{ "pickmode",4,0,4,nullptr },
{ "prop1",28,0,8,(void*)sub_000000014025BE40 },
{ "parMin1",28,0,12,(void*)sub_000000014025BD40 },
{ "parMax1",28,0,16,(void*)sub_000000014025BD40 },
{ "modMin1",2,0,20,nullptr },
{ "modMax1",2,0,24,nullptr },
{ "chance1",2,0,28,nullptr },
{ "prop2",28,0,32,(void*)sub_000000014025BE40 },
{ "parMin2",28,0,36,(void*)sub_000000014025BD40 },
{ "parMax2",28,0,40,(void*)sub_000000014025BD40 },
{ "modMin2",2,0,44,nullptr },
{ "modMax2",2,0,48,nullptr },
{ "chance2",2,0,52,nullptr },
{ "prop3",28,0,56,(void*)sub_000000014025BE40 },
{ "parMin3",28,0,60,(void*)sub_000000014025BD40 },
{ "parMax3",28,0,64,(void*)sub_000000014025BD40 },
{ "modMin3",2,0,68,nullptr },
{ "modMax3",2,0,72,nullptr },
{ "chance3",2,0,76,nullptr },
{ "prop4",28,0,80,(void*)sub_000000014025BE40 },
{ "parMin4",28,0,84,(void*)sub_000000014025BD40 },
{ "parMax4",28,0,88,(void*)sub_000000014025BD40 },
{ "modMin4",2,0,92,nullptr },
{ "modMax4",2,0,96,nullptr },
{ "chance4",2,0,100,nullptr },
{ "prop5",28,0,104,(void*)sub_000000014025BE40 },
{ "parMin5",28,0,108,(void*)sub_000000014025BD40 },
{ "parMax5",28,0,112,(void*)sub_000000014025BD40 },
{ "modMin5",2,0,116,nullptr },
{ "modMax5",2,0,120,nullptr },
{ "chance5",2,0,124,nullptr },
{ "prop6",28,0,128,(void*)sub_000000014025BE40 },
{ "parMin6",28,0,132,(void*)sub_000000014025BD40 },
{ "parMax6",28,0,136,(void*)sub_000000014025BD40 },
{ "modMin6",2,0,140,nullptr },
{ "modMax6",2,0,144,nullptr },
{ "chance6",2,0,148,nullptr },
{ "prop7",28,0,152,(void*)sub_000000014025BE40 },
{ "parMin7",28,0,156,(void*)sub_000000014025BD40 },
{ "parMax7",28,0,160,(void*)sub_000000014025BD40 },
{ "modMin7",2,0,164,nullptr },
{ "modMax7",2,0,168,nullptr },
{ "chance7",2,0,172,nullptr },
{ "prop8",28,0,176,(void*)sub_000000014025BE40 },
{ "parMin8",28,0,180,(void*)sub_000000014025BD40 },
{ "parMax8",28,0,184,(void*)sub_000000014025BD40 },
{ "modMin8",2,0,188,nullptr },
{ "modMax8",2,0,192,nullptr },
{ "chance8",2,0,196,nullptr },
{ "end",0,0,0,nullptr }
 };
 table->groupLink=(Linker*)sub_00000001407D2ED0();
 {
  Rows<Group> rows;Callback callback(groupVtable,&rows);
  DATATBLS_CompileTxt(version,"PropertyGroups","PropertyGroups","PropertyGroups",groupFields,200,&callback);
  Rows<Group> result;sub_000000014024C6B0(&result,&rows);FreeVector(&rows);
  auto target=&table->groups;if(target!=&result){FreeVector(target);sub_000000014024C6B0(target,&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 // Modern ordinary duplicate-name diagnostic; linkers remain opaque supported name/index APIs.
 if(gCheckDuplicateProperties&&table->propertyLink&&table->propertyLink->count>0){
  auto groupLink=table->groupLink;
  if(groupLink&&groupLink->count){Size count=groupLink->count;for(Size i=0;i<count;++i){const char*text=sub_00000001407D30E0(table->groupLink,(int)i);if(text&&*text&&sub_00000001407D3200(table->propertyLink,text)>=0)sub_00000001407D0360("Detected duplicate property group name and property name: index=%d, str=%s",(int)i,text);}}
 }
 // Supported tagged-code semantics: invalidate self/forward group references; unsigned comparison also normalizes existing negative indices to-1.
 for(Size i=0;i<table->groups.nSize;++i){Group*group=(Group*)table->groups.pData+i;GroupEntry*entry=group->entries;GroupEntry*end=entry+8;while(entry!=end){if(entry->code.type==1&&(Size)(long long)entry->code.index>=i)entry->code.index=-1;++entry;}}

}
