#include "D2Assert.h"
using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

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

// Actual32B typed schema from complete supported modern loader source.
struct D2BinFieldStrc{const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    struct DeferredInit{};
    __forceinline D2TxtRowVector(DeferredInit){}
    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140207E50

// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141639D00

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

// Complete primary DataTbls1939/BuildStateMask711, modern68B rows and43 mask kinds.
struct StateRow {unsigned char prefix[16];unsigned char nStateFlags[8];unsigned char tail[68-24];};
struct D2DataTables {
 unsigned char gap0[0x1F0];
 void* skillLink; // +0x1F0
 unsigned char gap1F8[0x18];
 void* eventsLink; // +0x210
 unsigned char gap218[0xB0];
 D2TxtRowVector states; // +0x2C8
 void* statesLink; // +0x2E0
 D2TxtRowVector masks; // +0x2E8
 unsigned* maskByFlag[43]; // +0x300
 D2TxtRowVector lists[8]; // +0x458
 unsigned char gap518[0x18];
 void* soundsLink; // +0x530
 unsigned char gap538[0x868];
 void* colorsLink; // +0xDA0
 unsigned char gapDA8[0x3C8];
 void* missilesLink; // +0x1170
 unsigned char gap1178[0xE0];
 void* overlayLink; // +0x1258
 unsigned char gap1260[0x48];
 void* statsLink; // +0x12A8
 unsigned char gap12B0[0xB0];
 void* itemTypesLink; // +0x1360
};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
extern const unsigned masks[]; // 0x0000000141578EC0
void* sub_0000000140761F90(); // 0x0000000140761F90
void sub_0000000140206DA0(D2TxtRowVector*,Size); // 0x0000000140206DA0
// iblis: differs equivalent24B scalarDWORD vector view of canonical Array ABI.
void sub_00000001400A5B80(D2TxtRowVector*,D2TxtRowVector*); // 0x00000001400A5B80
// Physical returned-result pointer ABI of the known ordinary24B BuildStateList result. Callee bodies remain opaque.
D2TxtRowVector* sub_0000000140201D50(D2TxtRowVector*,unsigned char,int); // 0x0000000140201D50
D2TxtRowVector* sub_0000000140201EB0(D2TxtRowVector*,unsigned char,int); // 0x0000000140201EB0
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
__forceinline void Assign(D2TxtRowVector*dest,D2TxtRowVector*src){if(dest!=src){FreeVector(dest);sub_00000001400A5B80(dest,src);}}
// Non-original unsigned64 view of the bounded0..42 mask-kind index; same actual reads. Constant bit-mask snapshot is immutable (Storm.h116).
__forceinline void BuildMask(unsigned char version,unsigned*mask,Size flag){auto tables=DATATBLS_GetDataTables(version);const unsigned flagMask=masks[flag&7];for(Size i=0;i<tables->states.nSize;++i){if(((StateRow*)tables->states.pData)[i].nStateFlags[flag>>3]&flagMask)mask[i>>5]|=masks[i&31];}}
// 0x0000000140201FF0
void DATATBLS_LoadStatesTxt(unsigned char version){
 auto tables=DATATBLS_GetDataTables(version);
 D2BinFieldStrc fields[]={
 {"state",17,0,0,&tables->statesLink},
 {"group",3,0,30,nullptr},
 {"nosend",29,0,16,nullptr},
 {"hide",29,2,16,nullptr},
 {"hidedead",29,3,16,nullptr},
 {"transform",29,4,16,nullptr},
 {"aura",29,1,16,nullptr},
 {"pgsv",29,5,16,nullptr},
 {"active",29,6,16,nullptr},
 {"remhit",29,7,16,nullptr},
 {"damblue",29,8,16,nullptr},
 {"damred",29,9,16,nullptr},
 {"attblue",29,10,16,nullptr},
 {"attred",29,11,16,nullptr},
 {"curse",29,12,16,nullptr},
 {"curable",29,13,16,nullptr},
 {"plrstaydeath",29,14,16,nullptr},
 {"monstaydeath",29,15,16,nullptr},
 {"bossstaydeath",29,16,16,nullptr},
 {"disguise",29,17,16,nullptr},
 {"bossinv",29,38,16,nullptr},
 {"meleeonly",29,39,16,nullptr},
 {"restrict",29,18,16,nullptr},
 {"blue",29,19,16,nullptr},
 {"armblue",29,20,16,nullptr},
 {"rfblue",29,21,16,nullptr},
 {"rcblue",29,22,16,nullptr},
 {"rlblue",29,23,16,nullptr},
 {"rpblue",29,24,16,nullptr},
 {"stambarblue",29,25,16,nullptr},
 {"armred",29,26,16,nullptr},
 {"rfred",29,27,16,nullptr},
 {"rcred",29,28,16,nullptr},
 {"rlred",29,29,16,nullptr},
 {"rpred",29,30,16,nullptr},
 {"exp",29,31,16,nullptr},
 {"shatter",29,32,16,nullptr},
 {"life",29,33,16,nullptr},
 {"udead",29,34,16,nullptr},
 {"green",29,35,16,nullptr},
 {"nooverlays",29,36,16,nullptr},
 {"notondead",29,40,16,nullptr},
 {"noclear",29,37,16,nullptr},
 {"overlay1",22,0,2,&tables->overlayLink},
 {"overlay2",22,0,4,&tables->overlayLink},
 {"overlay3",22,0,6,&tables->overlayLink},
 {"overlay4",22,0,8,&tables->overlayLink},
 {"pgsvoverlay",22,0,14,&tables->overlayLink},
 {"castoverlay",22,0,10,&tables->overlayLink},
 {"removerlay",22,0,12,&tables->overlayLink},
 {"stat",22,0,24,&tables->statsLink},
 {"setfunc",3,0,26,nullptr},
 {"remfunc",3,0,28,nullptr},
 {"missile",22,0,58,&tables->missilesLink},
 {"skill",22,0,56,&tables->skillLink},
 {"colorpri",4,0,32,nullptr},
 {"colorshift",4,0,33,nullptr},
 {"light-r",4,0,34,nullptr},
 {"light-g",4,0,35,nullptr},
 {"light-b",4,0,36,nullptr},
 {"onsound",22,0,38,&tables->soundsLink},
 {"offsound",22,0,40,&tables->soundsLink},
 {"itemtype",15,0,42,&tables->itemTypesLink},
 {"itemtrans",13,0,44,&tables->colorsLink},
 {"gfxtype",4,0,45,nullptr},
 {"gfxclass",3,0,46,nullptr},
 {"cltevent",22,0,48,&tables->eventsLink},
 {"clteventfunc",3,0,50,nullptr},
 {"cltactivefunc",3,0,52,nullptr},
 {"srvactivefunc",3,0,54,nullptr},
 {"canstack",4,0,60,nullptr},
 {"sunderfull",29,41,16,nullptr},
 {"sunder-res-reduce",29,42,16,nullptr},
 {"vfxweaponstate",2,0,64,nullptr},
 {"end",0,0,0,nullptr},
 };
 tables->statesLink=sub_0000000140761F90();
 {
  D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
  DATATBLS_CompileTxt(version,"states","states","states",fields,68,&callback);
  D2TxtRowVector result;D2TxtRowVector_MoveFrom(&result,&rows);FreeVector(&rows);
  auto target=&tables->states;if(target!=&result){FreeVector(target);D2TxtRowVector_MoveFrom(target,&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 D2_ASSERT(tables->states.nSize<=511);
 int blocks=(int)((tables->states.nSize+31)>>5);
 sub_0000000140206DA0(&tables->masks,(Size)(43*blocks));
 for(int flag=0;flag<43;++flag){tables->maskByFlag[flag]=(unsigned*)tables->masks.pData+flag*blocks;BuildMask(version,tables->maskByFlag[flag],flag);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201D50(&temp,version,5);Assign(&tables->lists[0],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201D50(&temp,version,12);Assign(&tables->lists[1],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201D50(&temp,version,13);Assign(&tables->lists[2],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201D50(&temp,version,17);Assign(&tables->lists[3],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201D50(&temp,version,18);Assign(&tables->lists[4],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201D50(&temp,version,6);Assign(&tables->lists[5],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201EB0(&temp,version,42);Assign(&tables->lists[6],source);FreeVector(&temp);}
 {D2TxtRowVector temp(D2TxtRowVector::DeferredInit{});auto source=sub_0000000140201EB0(&temp,version,64);Assign(&tables->lists[7],source);FreeVector(&temp);}
}


