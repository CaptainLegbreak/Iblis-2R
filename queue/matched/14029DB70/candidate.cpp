#include "D2Assert.h"
// Source-backed modern LevelGroups adaptation of the complete supported generic row-loader template.
// Independently corroborated by full source-positive Levels29E040: same group linker14B8, vector14A0/count14A8,24B records and computed membership20.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct Rows{void*data;Size size,capacity;__forceinline Rows():data(nullptr),size(0),capacity(0){}};
struct Callback{struct Functor{void*vtable;Rows*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,Rows*r):object(){object.rows=r;object.vtable=v;}};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs actual concrete32B field/40B row-callback views, all seven inputs retained.
struct Table_00000001407D2ED0;
Table_00000001407D2ED0* sub_00000001407D2ED0();   // 0x00000001407D2ED0
struct Array_1402A4B80;
void sub_00000001402A4B80(Array_1402A4B80* pThis, Array_1402A4B80* pOther);   // 0x00000001402A4B80
extern void*g_000000014172A1A8[]; // 0x000000014172A1A8
struct Group{int id,parent,threshold,effect;unsigned short name,pad;int levels;};
static_assert(sizeof(Group)==24,"current source-correlated group layout");
struct Tables{char beforeGroups[0x14A0];Rows groups;void*groupNames;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual16B dataset slots and source-proven LevelGroups24 vector/linker fields.
__forceinline void FreeVector(Rows*v){if(!(v->capacity&0x8000000000000000ull)){void*memory=v->data;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->data=nullptr;}}
// non-original: ordinary std::min const-reference semantics, header-light due the missing UCRT header in this stock environment.
inline const int&Minimum(const int&a,const int&b){return b<a?b:a;}
inline Group*GetGroup(unsigned char version,int index){if(index<=0)return nullptr;auto t=g_aDataTables[version].table;if(index>=static_cast<int>(t->groups.size))return nullptr;return static_cast<Group*>(t->groups.data)+index;}
unsigned short sub_000000014023D9F0(const char*); // 0x000000014023D9F0
// 0x000000014029DB70
void sub_000000014029DB70(unsigned char version){
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 Rows*groups;
 D2BinFieldStrc fields[]={
  {"LevelGroupId",18,0,0,&table->groupNames},
  {"ParentLevelGroupId",21,0,4,&table->groupNames},
  {"CompleteThreshold",2,0,8,nullptr},
  {"Effect",2,0,12,nullptr},
  {"NameString",24,0,16,reinterpret_cast<void*>(sub_000000014023D9F0)},
  {"end",0,0,0,nullptr},
 };
 table->groupNames=((void*)sub_00000001407D2ED0());
 {
  Rows rows;Callback callback(g_000000014172A1A8,&rows);
  DATATBLS_CompileTxt(version,"LevelGroups","LevelGroups","LevelGroups",fields,24,&callback);
  Rows result;sub_00000001402A4B80((Array_1402A4B80*)&result, (Array_1402A4B80*)&rows);FreeVector(&rows);
  groups=&table->groups;
  if(groups!=&result){FreeVector(groups);sub_00000001402A4B80((Array_1402A4B80*)groups, (Array_1402A4B80*)&result);}
  if(!(result.capacity&0x8000000000000000ull)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.data);}
 }
 auto first=static_cast<Group*>(groups->data),last=first+groups->size;
 if(first!=last){
 const int limit=100;
 do{
  // non-original: retain the actual selected-operand read after min pointer selection; the bound temporary lives through this full expression.
  int value;
  if(first->threshold<0)value=0;else value=*static_cast<const volatile int*>(&Minimum(first->threshold,limit));
  first->threshold=value;
  if(auto parent=GetGroup(version,first->parent))++parent->levels;
 }while(++first!=last);
 }
}
