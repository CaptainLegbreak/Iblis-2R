#include "D2Assert.h"
// Complete primary DataTbls.cpp DATATBLS_LoadSomeTxts, with current ordinary act-code, player-class name, and moncalc tables.
// Actual typed schema32/row-vector24/inline-callback40 from supported 93847 LoadShortTxt and LoadCodeTxt templates.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback{struct Functor{void*vtable;D2VectorStrc*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current concrete schema/callback views, all seven actual slots retained.
struct Table_00000001407D2ED0;
Table_00000001407D2ED0* CreateLinker();   // 0x00000001407D2ED0
void sub_000000014024D5D0(D2VectorStrc*,D2VectorStrc*); // 0x000000014024D5D0
// iblis: differs actual code-row specialization shares the physical 24-byte vector prefix.
struct Array_14024D750;
void sub_000000014024D750(Array_14024D750* pThis, Array_14024D750* pOther);   // 0x000000014024D750
void sub_00000001400BCAF0(D2VectorStrc*,D2VectorStrc*); // 0x00000001400BCAF0
// iblis: differs identical physical row-vector prefix for the proved 4/52/2-byte records.
void sub_000000014024BEB0(D2VectorStrc*,Size); // 0x000000014024BEB0
// iblis: differs actual 140-byte act-info vector uses this identical 24-byte vector prefix.
extern char g_00000001415F6C40[]; // 0x00000001415F6C40
extern void* g_0000000141725DC0[]; // 0x0000000141725DC0
extern void* g_0000000141725E40[]; // 0x0000000141725E40
extern void* g_0000000141725F20[]; // 0x0000000141725F20
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
template<int N>__forceinline void MoveRows(D2VectorStrc*a,D2VectorStrc*b);
template<>__forceinline void MoveRows<4>(D2VectorStrc*a,D2VectorStrc*b){sub_000000014024D5D0(a,b);}
template<>__forceinline void MoveRows<52>(D2VectorStrc*a,D2VectorStrc*b){sub_000000014024D750((Array_14024D750*)a, (Array_14024D750*)b);}
template<>__forceinline void MoveRows<2>(D2VectorStrc*a,D2VectorStrc*b){sub_00000001400BCAF0(a,b);}
// Real nontrivial row-vector value-return and assignment lifetimes from supported LoadCodeTxt/LoadShortTxt.
template<int N>struct RowVector:D2VectorStrc{
 __forceinline RowVector(){}
 __forceinline RowVector(RowVector&&other){MoveRows<N>(this,&other);}
 // non-original: returned temporary destruction reads its allocation after obtaining the allocator; internal row buffers retain the source snapshot-first destruction.
 __forceinline ~RowVector(){if(!(nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,pData);}}
 __forceinline RowVector&operator=(RowVector&&other){if(this!=&other){FreeVector(this);MoveRows<N>(this,&other);}return *this;}
};
template<int N>__forceinline RowVector<N> Load(unsigned char version,const char*name,const char*file,const char*table,D2BinFieldStrc*fields,void*vtable){
 D2VectorStrc rows;Callback callback(vtable,&rows);
 DATATBLS_CompileTxt(version,name,file,table,fields,N,&callback);
 RowVector<N> result;MoveRows<N>(&result,&rows);FreeVector(&rows);return result;
}
// Partial aggregate view: omitted ranges are actual unrelated data-table members, never local storage.
struct Tables{
 RowVector<52> PlayerClassRows; // +0x0
 void* PlayerClassLinker; // +0x18
 RowVector<4> bodylocsRows; // +0x20
 void* bodylocsLinker; // +0x38
 RowVector<4> StorePageRows; // +0x40
 void* StorePageLinker; // +0x58
 RowVector<4> ElemTypesRows; // +0x60
 void* ElemTypesLinker; // +0x78
 RowVector<4> HitClassRows; // +0x80
 void* HitClassLinker; // +0x98
 RowVector<4> MonModeRows; // +0xA0
 void* MonModeLinker; // +0xB8
 RowVector<4> PlrModeRows; // +0xC0
 void* PlrModeLinker; // +0xD8
 RowVector<4> actinfoRows; // +0xE0
 void* actinfoLinker; // +0xF8
 D2VectorStrc actDetails; // +0x100
 RowVector<4> skillcalcRows; // +0x118
 void* skillcalcLinker; // +0x130
 char omitted_138[48];
 RowVector<4> misscalcRows; // +0x168
 void* misscalcLinker; // +0x180
 char omitted_188[24];
 RowVector<4> moncalcRows; // +0x1A0
 void* moncalcLinker; // +0x1B8
 char omitted_1C0[24];
 RowVector<2> skillsRows; // +0x1D8
 void* skillsLinker; // +0x1F0
 RowVector<2> eventsRows; // +0x1F8
 void* eventsLinker; // +0x210
 RowVector<4> compcodeRows; // +0x218
 void* compcodeLinker; // +0x230
 RowVector<2> monaiRows; // +0x238
 void* monaiLinker; // +0x250
 char omitted_258[2864];
 RowVector<4> colorsRows; // +0xD88
 void* colorsLinker; // +0xDA0
 char omitted_DA8[584];
 RowVector<2> MonPlaceRows; // +0xFF0
 void* MonPlaceLinker; // +0x1008
};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// 0x000000014023DC40
void DATATBLS_LoadSomeTxts(unsigned char version){
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc actinfoFields[]={
  {"act", 10, 0, 0, &table->actinfoLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->actinfoLinker=((void*)CreateLinker());
 table->actinfoRows=Load<4>(version,"actinfo","actcode","actcode",actinfoFields,g_0000000141725F20);
 sub_000000014024BEB0(&table->actDetails,table->actinfoRows.nSize);
 D2BinFieldStrc compcodeFields[]={
  {"code", 10, 0, 0, &table->compcodeLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->compcodeLinker=((void*)CreateLinker());
 table->compcodeRows=Load<4>(version,"compcode","compcode","compcode",compcodeFields,g_0000000141725F20);
 D2BinFieldStrc PlayerClassFields[]={
  {"Player Class", 1, 47, 0, nullptr},
  {"code", 10, 0, 48, &table->PlayerClassLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->PlayerClassLinker=((void*)CreateLinker());
 table->PlayerClassRows=Load<52>(version,"PlayerClass","PlayerClass","PlayerClass",PlayerClassFields,g_0000000141725E40);
 D2BinFieldStrc bodylocsFields[]={
  {"code", 10, 0, 0, &table->bodylocsLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->bodylocsLinker=((void*)CreateLinker());
 table->bodylocsRows=Load<4>(version,"bodylocs",g_00000001415F6C40,g_00000001415F6C40,bodylocsFields,g_0000000141725F20);
 D2BinFieldStrc StorePageFields[]={
  {"code", 10, 0, 0, &table->StorePageLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->StorePageLinker=((void*)CreateLinker());
 table->StorePageRows=Load<4>(version,"StorePage",g_00000001415F6C40,g_00000001415F6C40,StorePageFields,g_0000000141725F20);
 D2BinFieldStrc ElemTypesFields[]={
  {"code", 10, 0, 0, &table->ElemTypesLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->ElemTypesLinker=((void*)CreateLinker());
 table->ElemTypesRows=Load<4>(version,"ElemTypes",g_00000001415F6C40,g_00000001415F6C40,ElemTypesFields,g_0000000141725F20);
 D2BinFieldStrc HitClassFields[]={
  {"code", 10, 0, 0, &table->HitClassLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->HitClassLinker=((void*)CreateLinker());
 table->HitClassRows=Load<4>(version,"HitClass",g_00000001415F6C40,"hitclass",HitClassFields,g_0000000141725F20);
 D2BinFieldStrc colorsFields[]={
  {"code", 10, 0, 0, &table->colorsLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->colorsLinker=((void*)CreateLinker());
 table->colorsRows=Load<4>(version,"colors",g_00000001415F6C40,g_00000001415F6C40,colorsFields,g_0000000141725F20);
 D2BinFieldStrc MonModeFields[]={
  {"code", 10, 0, 0, &table->MonModeLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->MonModeLinker=((void*)CreateLinker());
 table->MonModeRows=Load<4>(version,"MonMode",g_00000001415F6C40,g_00000001415F6C40,MonModeFields,g_0000000141725F20);
 D2BinFieldStrc PlrModeFields[]={
  {"code", 10, 0, 0, &table->PlrModeLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->PlrModeLinker=((void*)CreateLinker());
 table->PlrModeRows=Load<4>(version,"PlrMode",g_00000001415F6C40,g_00000001415F6C40,PlrModeFields,g_0000000141725F20);
 D2BinFieldStrc monaiFields[]={
  {"AI", 17, 0, 0, &table->monaiLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->monaiLinker=((void*)CreateLinker());
 table->monaiRows=Load<2>(version,"monai",g_00000001415F6C40,g_00000001415F6C40,monaiFields,g_0000000141725DC0);
 D2BinFieldStrc MonPlaceFields[]={
  {"code", 17, 0, 0, &table->MonPlaceLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->MonPlaceLinker=((void*)CreateLinker());
 table->MonPlaceRows=Load<2>(version,"MonPlace",g_00000001415F6C40,g_00000001415F6C40,MonPlaceFields,g_0000000141725DC0);
 D2BinFieldStrc skillcalcFields[]={
  {"code", 10, 0, 0, &table->skillcalcLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->skillcalcLinker=((void*)CreateLinker());
 table->skillcalcRows=Load<4>(version,"skillcalc",g_00000001415F6C40,g_00000001415F6C40,skillcalcFields,g_0000000141725F20);
 D2BinFieldStrc misscalcFields[]={
  {"code", 10, 0, 0, &table->misscalcLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->misscalcLinker=((void*)CreateLinker());
 table->misscalcRows=Load<4>(version,"misscalc",g_00000001415F6C40,g_00000001415F6C40,misscalcFields,g_0000000141725F20);
 D2BinFieldStrc moncalcFields[]={
  {"code", 10, 0, 0, &table->moncalcLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->moncalcLinker=((void*)CreateLinker());
 table->moncalcRows=Load<4>(version,"moncalc",g_00000001415F6C40,g_00000001415F6C40,moncalcFields,g_0000000141725F20);
 D2BinFieldStrc skillsFields[]={
  {"skill", 17, 0, 0, &table->skillsLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->skillsLinker=((void*)CreateLinker());
 table->skillsRows=Load<2>(version,"skills",g_00000001415F6C40,g_00000001415F6C40,skillsFields,g_0000000141725DC0);
 D2BinFieldStrc eventsFields[]={
  {"event", 17, 0, 0, &table->eventsLinker},
  {"end", 0, 0, 0, nullptr},
 };
 table->eventsLinker=((void*)CreateLinker());
 table->eventsRows=Load<2>(version,"events",g_00000001415F6C40,g_00000001415F6C40,eventsFields,g_0000000141725DC0);
}
