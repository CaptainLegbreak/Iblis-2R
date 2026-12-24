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

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};


// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014163DDA8

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60
// iblis: differs the same parameters, under the types this unit uses

// Full LvlTbls384/InitPortal347 source; exact156B records, actualdata loader (not executable loading).
struct LevelDef{unsigned char prefix[140];int portal;unsigned char tail[12];};
struct PortalArray{unsigned*pData;Size nCount;Size nCapacity:63;Size bNotOwned:1;};
void sub_000000014009C760(PortalArray*,Size); // 0x000000014009C760
// iblis: differs equivalent24B scalarDWORD array view, same4B elements andownership.
struct D2DataTables{unsigned char before[0x1468];int nLevelsCount;unsigned char gap[0x14A0 - 0x146C];D2TxtRowVector levelDefs;unsigned char gap2[0x18A8 - 0x14B8];PortalArray portals;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
struct Array_14025CCA0;
void sub_000000014025CCA0(Array_14025CCA0*, Array_14025CCA0*); // 0x000000014025CCA0
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
// Labelled Win64 numeric referenceidentity, same alias-safe append as independentlyexact ushorthelpers.
__forceinline void Append(PortalArray*self,const unsigned&value){
 Size relative=(Size)(((__int64)(Size)&value-(__int64)(Size)self->pData)>>2);
 if(self->nCount==self->nCapacity)sub_000000014009C760(self,self->nCapacity+1);
 auto dest=self->pData+self->nCount;
 if(relative<self->nCount)*dest=self->pData[relative];else *dest=value;
 ++self->nCount;
}
// Non-original typed portal-field accessor; exactly the same single read.
__forceinline bool Portal(const LevelDef&record){return record.portal!=0;}
__forceinline int GetLevelsCount(unsigned char version){return DATATBLS_GetDataTables(version)->nLevelsCount;}
// Actual primary InitPortalLevels347 inlined, dataset-aware modern vector publication.
__forceinline void InitPortalLevels(LevelDef*records,unsigned char version){
 auto tables=DATATBLS_GetDataTables(version);Size count=0;
 for(int i=0;i<GetLevelsCount(version);++i)if(Portal(records[i]))++count;
 const Size& portalCount=count;
 sub_000000014009C760(&tables->portals,portalCount);
 auto record=records;
 for(int i=0;i<GetLevelsCount(version);++record,++i){unsigned value=(unsigned)i;if(record->portal)Append(&tables->portals,value);}
}
// 0x0000000140257E80
void DATATBLS_LoadLevelDefsBin(unsigned char version){
 D2BinFieldStrc fields[]={
 {"QuestFlag",2,0,0,nullptr},
 {"QuestFlagEx",2,0,4,nullptr},
 {"Layer",2,0,8,nullptr},
 {"SizeX",2,0,12,nullptr},
 {"SizeY",2,0,24,nullptr},
 {"SizeX(N)",2,0,16,nullptr},
 {"SizeY(N)",2,0,28,nullptr},
 {"SizeX(H)",2,0,20,nullptr},
 {"SizeY(H)",2,0,32,nullptr},
 {"OffsetX",2,0,36,nullptr},
 {"OffsetY",2,0,40,nullptr},
 {"Depend",2,0,44,nullptr},
 {"DrlgType",2,0,48,nullptr},
 {"LevelType",2,0,52,nullptr},
 {"SubType",2,0,56,nullptr},
 {"SubTheme",2,0,60,nullptr},
 {"SubWaypoint",2,0,64,nullptr},
 {"SubShrine",2,0,68,nullptr},
 {"Vis0",2,0,72,nullptr},
 {"Vis1",2,0,76,nullptr},
 {"Vis2",2,0,80,nullptr},
 {"Vis3",2,0,84,nullptr},
 {"Vis4",2,0,88,nullptr},
 {"Vis5",2,0,92,nullptr},
 {"Vis6",2,0,96,nullptr},
 {"Vis7",2,0,100,nullptr},
 {"Warp0",2,0,104,nullptr},
 {"Warp1",2,0,108,nullptr},
 {"Warp2",2,0,112,nullptr},
 {"Warp3",2,0,116,nullptr},
 {"Warp4",2,0,120,nullptr},
 {"Warp5",2,0,124,nullptr},
 {"Warp6",2,0,128,nullptr},
 {"Warp7",2,0,132,nullptr},
 {"Intensity",4,0,136,nullptr},
 {"Red",4,0,137,nullptr},
 {"Green",4,0,138,nullptr},
 {"Blue",4,0,139,nullptr},
 {"Portal",2,0,140,nullptr},
 {"Position",2,0,144,nullptr},
 {"SaveMonsters",2,0,148,nullptr},
 {"LOSDraw",2,0,152,nullptr},
 {"end",0,0,0,nullptr},
 };
 auto tables=DATATBLS_GetDataTables(version);
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"Levels","leveldefs","leveldefs",fields,156,&callback);
 D2TxtRowVector result;sub_000000014025CCA0(reinterpret_cast<Array_14025CCA0*>(&result),reinterpret_cast<Array_14025CCA0*>(&rows));FreeVector(&rows);
 auto target=&tables->levelDefs;if(target!=&result){FreeVector(target);sub_000000014025CCA0(reinterpret_cast<Array_14025CCA0*>(target),reinterpret_cast<Array_14025CCA0*>(&result));}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 InitPortalLevels((LevelDef*)tables->levelDefs.pData,version);
}

