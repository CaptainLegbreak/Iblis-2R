#include "D2Assert.h"
// Complete primary DataTbls PetType schema adapted to current200B rows; current distinct-group count uses source-proven integer chained-hash table helpers.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){} ~D2VectorStrc();};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141639B20[]; // 0x0000000141639B20
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
void sub_0000000140207360(D2VectorStrc*,D2VectorStrc*); // 0x0000000140207360
struct Tables{char gap[0x12F8];D2VectorStrc pets;void*petLink;int groups;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);v->pData=nullptr;}}

void* sub_0000000140761F90(); // 0x0000000140761F90
int ParseString(void*,char*,int*,int); // 0x00000001401F88B0
struct InsertResult_1401549D0{void*pNode;void*pPrev;void*pNext;bool bInserted;};
// Actual32B chained-hash header from independently verified097090, and member insertion ABI from1890E0.
struct Set_1401549D0{Size nBucketCount;void*pBuckets;Size nSize;float fMaxLoadFactor; __forceinline Set_1401549D0():nBucketCount(8),pBuckets(nullptr),nSize(0),fMaxLoadFactor(1.0f){} ~Set_1401549D0();
 InsertResult_1401549D0 Insert(const int&); // 0x000000014011B010
};
void sub_0000000140086A40_Rehash(Set_1401549D0*,Size); // 0x0000000140086A40
// iblis: differs same proven32B hash-header layout; opaque implementation unchanged.
void Member_14006EFD0(Set_1401549D0*); // 0x0000000140077120
// iblis: differs same proven hash-header first16B consumed by actual destructor.
__forceinline Set_1401549D0::~Set_1401549D0(){Member_14006EFD0(this);}
struct Pet{char before[8];int pool;char after[188];};
static_assert(sizeof(Pet)==200,"actual record");
__forceinline Pet* GetPet(unsigned char version,int index){auto t=g_aDataTables[version].table;if(index<0||(Size)index>=t->pets.nSize)return nullptr;return (Pet*)t->pets.pData+index;}

__forceinline D2VectorStrc::~D2VectorStrc(){FreeVector(this);}
__forceinline D2VectorStrc LoadRows(unsigned char version,D2BinFieldStrc*fields){
 D2VectorStrc rows;Callback callback(g_0000000141639B20,&rows);
 DATATBLS_CompileTxt(version,"pettype","pettype","pettype",fields,200,&callback);
 D2VectorStrc result;sub_0000000140207360(&result,&rows);return result;
}
// 0x0000000140203640
void DATATBLS_LoadPetTypeTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "pet type",18,0,0,&table->petLink },
{ "group",3,0,12,nullptr },
{ "pool",2,0,8,nullptr },
{ "basemax",3,0,14,nullptr },
{ "warp",29,0,4,nullptr },
{ "range",29,1,4,nullptr },
{ "partysend",29,2,4,nullptr },
{ "unsummon",29,3,4,nullptr },
{ "automap",29,4,4,nullptr },
{ "drawhp",29,5,4,nullptr },
{ "icontype",4,0,18,nullptr },
{ "baseicon",1,32,19,nullptr },
{ "mclass1",3,0,182,nullptr },
{ "micon1",1,32,51,nullptr },
{ "overridename1",24,0,192,(void*)ParseString },
{ "mclass2",3,0,184,nullptr },
{ "micon2",1,32,83,nullptr },
{ "overridename2",24,0,194,(void*)ParseString },
{ "mclass3",3,0,186,nullptr },
{ "micon3",1,32,115,nullptr },
{ "overridename3",24,0,196,(void*)ParseString },
{ "mclass4",3,0,188,nullptr },
{ "micon4",1,32,147,nullptr },
{ "overridename4",24,0,198,(void*)ParseString },
{ "name",24,0,16,(void*)ParseString },
{ "end",0,0,0,nullptr }
 };
 table->petLink=sub_0000000140761F90();
 {
  D2VectorStrc result=LoadRows(version,fields);
  auto target=&table->pets;
  if(target!=&result){FreeVector(target);sub_0000000140207360(target,&result);}
 }

 Set_1401549D0 groups;
 // non-original: explicit generic hash reserve arithmetic retains the actual unsigned64 size conversion and float load-factor API.
 Size requested=(Size)((float)(Size)(long long)(int)g_aDataTables[version].table->pets.nSize/groups.fMaxLoadFactor+1.0f);
 sub_0000000140086A40_Rehash(&groups,requested);
 for(int i=0;i<(int)g_aDataTables[version].table->pets.nSize;++i){auto row=GetPet(version,i);if(row){int value=row->pool;if(value)groups.Insert(value);}}
 table->groups=(int)groups.nSize;
}


