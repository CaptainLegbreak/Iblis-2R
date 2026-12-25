#include "D2Assert.h"
using Size = unsigned long long;

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){} };
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

// Ordinary Item UI category data: independently anchored by the complete
// ItemTypes source's UICategory field and the same table1320/linker1338.
struct ItemUICategory {unsigned short id;char name[6];unsigned char isEquipment,parentCategory,qualityFilter,numColumns;};
static_assert(sizeof(ItemUICategory)==12,"category row extent");
struct ItemUICategoryLinker {char otherMetadata[0x28];Size nameCount;};
extern void* gpUICategoryVTable[]; // 0x000000014163BFD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,D2TxtRowCallback*); // 0x0000000140203F60
// iblis: differs the same address and registers; this unit uses its own names for the types
void MoveCategoryRows(D2TxtRowVector*,D2TxtRowVector*); // 0x00000001402201C0
// iblis: differs the same address and registers; this unit uses its own names for the types
void* CreateLinker(); // 0x0000000140761F90
// iblis: differs the same address and registers; this unit uses its own names for the types
int AddLinkerName(ItemUICategoryLinker*,const char*,int); // 0x00000001407623F0
// iblis: differs the same address and registers; this unit uses its own names for the types
struct D2DataTables {char otherTables[0x1300];D2TxtRowVector categories;ItemUICategoryLinker*uiLinker;};
struct D2DataTablesSlotStrc {D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// Non-original ordinary range/action abstraction, equivalent to applying the
// captured initial-name-count registration action to every category row.
template<class Iterator,class Action>__forceinline void ForEachCategory(Iterator first,Iterator last,Action action){for(;first!=last;++first)action(*first);}
// Standard supported32B schema/40B typed callback/24B row vector loader.
// All current ordinary metadata columns retained, and empty-linker postpass is
// corroborated by the existing Unique/Items name-linker reconstruction pattern.
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x000000014021D7B0
void DATATBLS_LoadItemUICategoriesTxt(unsigned char version){
    ScopeObject tScope;   // non-original: no code, see ScopeObject
 auto table=GetTables(version);auto&link=table->uiLinker;
 D2BinFieldStrc fields[]={
  {"Name",19,5,0,&link},
  {"isEquipment",4,0,8,nullptr},
  {"ParentCategory",23,0,9,&link},
  {"QualityFilter",4,0,10,nullptr},
  {"NumColumns",4,0,11,nullptr},
  {"end",0,0,0,nullptr},
 };
 link=static_cast<ItemUICategoryLinker*>(CreateLinker());
 D2TxtRowVector*target;
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpUICategoryVTable,&rows);
 DATATBLS_CompileTxt(version,"ItemUICategories","ItemUICategories","ItemUICategories",fields,sizeof(ItemUICategory),&callback);
 D2TxtRowVector result;MoveCategoryRows(&result,&rows);
 if(!(rows.nCapacity&0x8000000000000000ULL)){auto memory=rows.pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);rows.pData=nullptr;}
 target=&table->categories;
 if(target!=&result){if(target->nCapacity>=0){auto memory=target->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);target->pData=nullptr;}MoveCategoryRows(target,&result);}
 if(!(result.nCapacity&0x8000000000000000ULL)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 D2_ASSERT(link);
 Size nameCount=link->nameCount;
 auto first=static_cast<ItemUICategory*>(target->pData);
 auto last=first+target->nSize;
 ForEachCategory(first,last,[nameCount,&link](ItemUICategory&row){if(!nameCount)AddLinkerName(link,row.name,0);});
}
