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

extern void* gpRowFunctorVTable[];   // 0x000000014163C000

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x0000000140203F60

// Full ordinary ItemTbls1397 stat schema and operation/description preprocessing; modern divide removal andadvdisplay field.
struct OpData{unsigned short nOpBase,nStat;unsigned char nOp,nOpParam;};
struct StatRow{unsigned short wStatId;unsigned char pad02[2],nItemStatFlags[4],beforeDesc[0x30-8];short nDescPriority;unsigned char nDescFunc,otherDesc[0x4D-0x33];unsigned char bIsBaseOfOtherStatOp,bHasOpStatData,bHasOpApplyingToItem,nOp,nOpParam;unsigned short wOpBase,wOpStat[3],wStatsAffected[64];OpData pOpStatData[16];unsigned char pad13A[2];int nStuff;unsigned char advancedDisplay;};
static_assert(sizeof(StatRow)==324,"actualrecordstride");
struct Desc{unsigned short wStatId;short nDescPriority;};
struct ShortArray{unsigned short*data;Size size;Size capacity:63;Size notOwned:1;};
struct D2DataTables{unsigned char before[0x210];void*eventsLink;unsigned char gap[0x1290-0x218];D2TxtRowVector stats;void*statsLink;ShortArray descriptors;unsigned char gap2[0x14F0-0x12C8];int nStuff,nShiftedStuff;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
void sub_00000001402203F0(D2TxtRowVector*,D2TxtRowVector*); // 0x00000001402203F0
void sub_0000000140206AC0(ShortArray*,Size); // 0x0000000140206AC0
// iblis: differs equivalent24B scalarushort Array ABI.
void* sub_0000000140761F90(); // 0x0000000140761F90
int ParseString(void*,char*,int*,int); // 0x00000001401F88B0
int sub_000000014021B0E0(const void*,const void*); // 0x000000014021B0E0
extern "C" void qsort(void*,Size,Size,int(__cdecl*)(const void*,const void*));
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
// 0x000000014021B100
void DATATBLS_LoadItemStatCostTxt(unsigned char version){
 Desc pStatsWithDescFunc[511];auto tables=DATATBLS_GetDataTables(version);
 D2BinFieldStrc fields[]={
 {"stat",17,0,0,&tables->statsLink},
 {"send bits",4,0,8,nullptr},
 {"send param bits",4,0,9,nullptr},
 {"multiply",2,0,12,nullptr},
 {"add",2,0,16,nullptr},
 {"valshift",4,0,20,nullptr},
 {"minaccr",2,0,40,nullptr},
 {"save bits",4,0,21,nullptr},
 {"save add",2,0,24,nullptr},
 {"save param bits",2,0,32,nullptr},
 {"1.09-save bits",4,0,22,nullptr},
 {"1.09-save add",2,0,28,nullptr},
 {"encode",4,0,44,nullptr},
 {"send other",29,0,4,nullptr},
 {"signed",29,1,4,nullptr},
 {"updateanimrate",29,8,4,nullptr},
 {"fmin",29,9,4,nullptr},
 {"damagerelated",29,2,4,nullptr},
 {"direct",29,3,4,nullptr},
 {"fcallback",29,10,4,nullptr},
 {"saved",29,11,4,nullptr},
 {"csvsigned",29,12,4,nullptr},
 {"csvbits",4,0,10,nullptr},
 {"csvparam",4,0,11,nullptr},
 {"maxstat",22,0,46,&tables->statsLink},
 {"itemevent1",22,0,68,&tables->eventsLink},
 {"itemeventfunc1",3,0,72,nullptr},
 {"itemevent2",22,0,70,&tables->eventsLink},
 {"itemeventfunc2",3,0,74,nullptr},
 {"descpriority",3,0,48,nullptr},
 {"descfunc",4,0,50,nullptr},
 {"descval",4,0,51,nullptr},
 {"descstrpos",24,0,52,(void*)ParseString},
 {"descstrneg",24,0,54,(void*)ParseString},
 {"descstr2",24,0,56,(void*)ParseString},
 {"dgrp",3,0,58,nullptr},
 {"dgrpfunc",4,0,60,nullptr},
 {"dgrpval",4,0,61,nullptr},
 {"dgrpstrpos",24,0,62,(void*)ParseString},
 {"dgrpstrneg",24,0,64,(void*)ParseString},
 {"dgrpstr2",24,0,66,(void*)ParseString},
 {"keepzero",4,0,76,nullptr},
 {"op",4,0,80,nullptr},
 {"op base",22,0,82,&tables->statsLink},
 {"op param",4,0,81,nullptr},
 {"op stat1",22,0,84,&tables->statsLink},
 {"op stat2",22,0,86,&tables->statsLink},
 {"op stat3",22,0,88,&tables->statsLink},
 {"stuff",2,0,316,nullptr},
 {"advdisplay",4,0,320,nullptr},
 {"end",0,0,0,nullptr},
 };
 tables->statsLink=sub_0000000140761F90();
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"ItemStatCost","ItemStatCost","ItemStatCost",fields,324,&callback);
 D2TxtRowVector result;sub_00000001402203F0(&result,&rows);FreeVector(&rows);
 auto target=&tables->stats;if(target!=&result){FreeVector(target);sub_00000001402203F0(target,&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 D2_ASSERT(tables->stats.nSize<=511);
 tables->nStuff=((StatRow*)tables->stats.pData)->nStuff;
 if(tables->nStuff<=0||tables->nStuff>8)tables->nStuff=6;
 tables->nShiftedStuff=(1<<tables->nStuff)-1;
 auto pTxt=(StatRow*)tables->stats.pData;
 for(Size i=0;i<tables->stats.nSize;++i)for(int j=0;j<64;++j)pTxt[i].wStatsAffected[j]=0xFFFF;
 for(Size i=0;i<tables->stats.nSize;++i){
 auto p=(StatRow*)tables->stats.pData+i;
 if(p->nOp>0&&p->nOp<14){
 if(p->wOpBase<tables->stats.nSize){auto base=(StatRow*)tables->stats.pData+p->wOpBase;base->bIsBaseOfOtherStatOp=1;int j=0;for(;j<64;++j)if(base->wStatsAffected[j]>=tables->stats.nSize)break;if(j<64)base->wStatsAffected[j]=(unsigned short)i;if(p->nOp==4||p->nOp==5)p->bHasOpApplyingToItem=1;}
 for(int k=0;k<3;++k){
 p->bIsBaseOfOtherStatOp=1; // Actual modern publication precedes the next dependent-stat validation.
 int statId=p->wOpStat[k];if((Size)statId>=tables->stats.nSize)break;
 auto dest=(StatRow*)tables->stats.pData+statId;int j=0;for(;j<16;++j)if(!dest->pOpStatData[j].nOp)break;
 if(j<16){dest->pOpStatData[j].nStat=(unsigned short)i;dest->pOpStatData[j].nOp=p->nOp;dest->pOpStatData[j].nOpBase=p->wOpBase;dest->pOpStatData[j].nOpParam=p->nOpParam;dest->bHasOpStatData=1;
 // Modern bit positions after legacyitemspecific removal, exactly the same HP/mana/stamina source cases.
 if(i==7||statId==7)p->nItemStatFlags[0]|=0x30;else if(i==9||statId==9)p->nItemStatFlags[0]|=0x50;else if(i==11||statId==11)p->nItemStatFlags[0]|=0x90;
 }
 }
 }else p->nOp=0;
 }
 Size count=0;for(Size i=0;i<tables->stats.nSize;++i){auto p=(StatRow*)tables->stats.pData+i;if(p->nDescFunc){pStatsWithDescFunc[count].wStatId=(unsigned short)i;pStatsWithDescFunc[count].nDescPriority=p->nDescPriority;++count;}}
 qsort(pStatsWithDescFunc,count,sizeof(Desc),sub_000000014021B0E0);
 sub_0000000140206AC0(&tables->descriptors,count);
 auto out=tables->descriptors.data;for(auto p=pStatsWithDescFunc,last=p+count;p!=last;++p,++out)*out=p->wStatId;
}

